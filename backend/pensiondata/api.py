from django.http import JsonResponse
from django.views.decorators.http import require_GET

from .models import Publication


@require_GET
def latest(request):
    publication = Publication.objects.order_by("-id").first()
    if publication is None:
        return JsonResponse({"code": "pension_data_not_published"}, status=404)
    return JsonResponse({"payload": publication.payload, "sha256": publication.sha256})
