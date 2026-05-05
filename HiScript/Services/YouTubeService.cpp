#include "YouTubeService.h"

using namespace System;

namespace HiScript {

    String^ YouTubeService::BuildEmbedHtml(String^ videoId, String^ title) {
        String^ safeId = (videoId == nullptr) ? "" : videoId->Replace("\"", "");
        String^ safeTitle = (title == nullptr) ? "" : title->Replace("\"", "");
        String^ embed = String::Format(
            "https://www.youtube.com/embed/{0}?autoplay=1&rel=0&modestbranding=1",
            safeId);
        return String::Format(
            "<!doctype html><html><head><meta charset='utf-8'><title>{1}</title>"
            "<style>html,body{{margin:0;padding:0;background:#0A0E1A;height:100%;overflow:hidden;}}"
            "iframe{{width:100%;height:100%;border:0;}}</style></head>"
            "<body><iframe src='{0}' allow='autoplay; fullscreen' allowfullscreen></iframe>"
            "</body></html>",
            embed, safeTitle);
    }

    String^ YouTubeService::ExternalUrl(String^ videoId) {
        return "https://www.youtube.com/watch?v=" + videoId;
    }
}
