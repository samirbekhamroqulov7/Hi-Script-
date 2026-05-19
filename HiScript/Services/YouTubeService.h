#pragma once
// =============================================================
// Hi Script! — формирование embed HTML для YouTube.
// =============================================================

using namespace System;

namespace HiScript {

    public ref class YouTubeService abstract sealed {
    public:
        // Сгенерировать прямую embed-ссылку YouTube.
        static String^ EmbedUrl(String^ videoId);

        // Сгенерировать HTML-страницу с iframe YouTube для WebBrowser-контрола.
        static String^ BuildEmbedHtml(String^ videoId, String^ title);

        // Сгенерировать ссылку, которая открывается во внешнем браузере.
        static String^ ExternalUrl(String^ videoId);
    };
}
