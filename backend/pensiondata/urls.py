from django.urls import path

from .api import latest

urlpatterns = [path("latest/", latest, name="pension-data-latest")]
