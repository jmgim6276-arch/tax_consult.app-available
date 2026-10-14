from django import forms
from django.contrib import admin, messages
from django.core.exceptions import PermissionDenied, ValidationError
from django.http import HttpResponseRedirect
from django.template.response import TemplateResponse
from django.urls import path, reverse

from accounts.admin import site
from .models import PensionBase, Publication
from .regions import REGIONS
from .services import canonical, digest, draft_entries, publish


class PublishForm(forms.Form):
    fingerprint = forms.CharField(widget=forms.HiddenInput)
    reason = forms.CharField(label="发布说明", max_length=240, widget=forms.Textarea(attrs={"rows": 2, "cols": 65}))


@admin.register(PensionBase, site=site)
class PensionBaseAdmin(admin.ModelAdmin):
    list_display = ("region", "base_year", "amount", "source", "updated_at")
    list_filter = ("base_year", "region")
    search_fields = ("region", "source")
    list_per_page = 50
    change_list_template = "admin/pensiondata/change_list.html"
    readonly_fields = ("updated_at",)
    save_as = True

    def get_search_results(self, request, queryset, search_term):
        results, duplicates = super().get_search_results(request, queryset, search_term)
        matched = [key for key, name in REGIONS if search_term.strip() and search_term.strip() in name]
        if matched:
            results = results | queryset.filter(region__in=matched)
        return results, duplicates

    def get_urls(self):
        return [path("publish/", self.admin_site.admin_view(self.publish_view), name="pensiondata_publish")] + super().get_urls()

    def changelist_view(self, request, extra_context=None):
        context = dict(extra_context or {})
        context["can_publish"] = request.user.has_perm("pensiondata.publish_pensiondata")
        return super().changelist_view(request, context)

    def publish_view(self, request):
        if not request.user.has_perm("pensiondata.publish_pensiondata"):
            raise PermissionDenied
        entries, draft_error = [], ""
        try:
            entries = draft_entries()
        except ValidationError as error:
            draft_error = "；".join(error.messages)
        form = PublishForm(request.POST or None, initial={"fingerprint": digest(canonical(entries))})
        if request.method == "POST" and form.is_valid() and not draft_error:
            try:
                publication = publish(request.user, form.cleaned_data["reason"], form.cleaned_data["fingerprint"])
            except ValidationError as error:
                form.add_error(None, "；".join(error.messages))
            else:
                self.log_addition(request, publication, "发布养老金计发基数完整快照")
                messages.success(request, f"已发布版本 {publication.pk}，共 {publication.entry_count} 条。客户端点击更新后生效。")
                return HttpResponseRedirect(reverse("admin:pensiondata_publication_change", args=[publication.pk]))
        context = {
            **self.admin_site.each_context(request), "title": "核对并发布养老金计发基数",
            "opts": self.model._meta, "form": form, "entries": entries, "draft_error": draft_error,
        }
        return TemplateResponse(request, "admin/pensiondata/publish.html", context)


@admin.register(Publication, site=site)
class PublicationAdmin(admin.ModelAdmin):
    list_display = ("id", "published_at", "entry_count", "published_by", "reason", "sha256")
    readonly_fields = ("id", "published_at", "published_by", "reason", "entry_count", "sha256", "payload")
    actions = None

    def has_add_permission(self, request):
        return False

    def has_change_permission(self, request, obj=None):
        return False

    def has_delete_permission(self, request, obj=None):
        return False
