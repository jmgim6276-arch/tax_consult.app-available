from accounts import api
from accounts.admin import site
from django.conf import settings
from django.contrib.staticfiles.views import serve
from django.urls import include, path, re_path

urlpatterns = [
    path("admin/", site.urls),
    path("health/", api.health),
    path("api/v1/pension/", include("pensiondata.urls")),
    path("api/v1/auth/activate/", api.ActivateView.as_view()),
    path("api/v1/auth/register/", api.RegisterView.as_view()),
    path("api/v1/auth/login/", api.LoginView.as_view()),
    path("api/v1/auth/refresh/", api.RefreshView.as_view()),
    path("api/v1/auth/logout/", api.LogoutView.as_view()),
    path("api/v1/me/", api.MeView.as_view()),
    path("api/v1/devices/<uuid:device_id>/release/", api.ReleaseView.as_view()),
]
if settings.LOCAL:
    urlpatterns += [re_path(r"^static/(?P<path>.*)$", lambda request, path: serve(request, path, insecure=True))]
