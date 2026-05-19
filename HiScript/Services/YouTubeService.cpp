#include "YouTubeService.h"

using namespace System;

namespace HiScript {

    // Безопасное HTML/JS экранирование самой видео-id (на YouTube она алфавитно-цифровая,
    // но на всякий случай вырезаем кавычки и обратные кавычки).
    static String^ SanitizeVideoId(String^ id) {
        if (id == nullptr) return "";
        String^ s = id;
        s = s->Replace("\"", "")->Replace("'", "")->Replace("`", "")
             ->Replace("<",  "")->Replace(">", "")->Replace("&", "");
        return s;
    }

    // Безопасное HTML-экранирование заголовка для тега <title>.
    static String^ SanitizeTitle(String^ title) {
        if (title == nullptr) return "YouTube";
        return title->Replace("&", "&amp;")
                    ->Replace("<", "&lt;")
                    ->Replace(">", "&gt;")
                    ->Replace("\"", "&quot;")
                    ->Replace("'", "&#39;");
    }

    String^ YouTubeService::EmbedUrl(String^ videoId) {
        String^ safeId = SanitizeVideoId(videoId);
        // Используем `youtube.com/embed/...` (а НЕ `youtube-nocookie.com`),
        // потому что nocookie-домен иногда возвращает 401 на старом IE-WebBrowser.
        return String::Format(
            "https://www.youtube.com/embed/{0}"
            "?autoplay=1&rel=0&modestbranding=1&playsinline=1&fs=1"
            "&enablejsapi=1&origin=https%3A%2F%2Fwww.youtube.com",
            safeId);
    }

    String^ YouTubeService::BuildEmbedHtml(String^ videoId, String^ title) {
        String^ safeId    = SanitizeVideoId(videoId);
        String^ safeTitle = SanitizeTitle(title);

        // Параметры EmbedUrl:
        //   autoplay=1     — старт сразу;
        //   rel=0          — не показывать чужие ролики в конце;
        //   modestbranding=1 — спрятать большие лого YouTube;
        //   playsinline=1  — на мобильных не уходить в полноэкранный режим;
        //   fs=1           — разрешить fullscreen-кнопку;
        //   enablejsapi=1  — разрешить общение через postMessage;
        //   origin=...     — требование IFrame Player API.
        String^ embedUrl = EmbedUrl(safeId);

        // HTML-страница, в которую заворачиваем iframe. Меньше всего регрессий
        // при работе из под старого IE-WebBrowser, если использовать минимум CSS,
        // явный `<!doctype html>` и `<meta http-equiv="X-UA-Compatible" content="IE=edge">`.
        // Если iframe не загрузится за 8 секунд — показываем кнопку «Открыть на YouTube»
        // прямо в HTML, чтобы пользователь всё равно мог посмотреть ролик.
        String^ html = String::Format(
            "<!doctype html>\n"
            "<html lang='ru'>\n"
            "<head>\n"
            "  <meta charset='utf-8'>\n"
            "  <meta http-equiv='X-UA-Compatible' content='IE=edge'>\n"
            "  <meta name='viewport' content='width=device-width, initial-scale=1'>\n"
            "  <title>{1}</title>\n"
            "  <style>\n"
            "    html,body{{margin:0;padding:0;width:100%;height:100%;background:#0A0E1A;color:#E8F4FD;"
            "font-family:'Segoe UI',Arial,sans-serif;overflow:hidden;}}\n"
            "    .wrap{{position:absolute;inset:0;}}\n"
            "    iframe{{position:absolute;inset:0;width:100%;height:100%;border:0;}}\n"
            "    .overlay{{position:absolute;left:50%;top:50%;transform:translate(-50%,-50%);"
            "padding:16px 22px;background:rgba(15,22,38,.85);border:1px solid #00FFB2;border-radius:8px;"
            "text-align:center;font-size:15px;display:none;}}\n"
            "    .overlay a{{color:#00FFB2;text-decoration:none;font-weight:bold;}}\n"
            "    .overlay a:hover{{text-decoration:underline;}}\n"
            "    .loading{{position:absolute;left:50%;top:50%;transform:translate(-50%,-50%);"
            "color:#00FFB2;font-size:16px;}}\n"
            "  </style>\n"
            "</head>\n"
            "<body>\n"
            "  <div class='wrap'>\n"
            "    <div id='loading' class='loading'>Загрузка видео…</div>\n"
            "    <iframe id='player' src='{0}' allow='autoplay; encrypted-media; fullscreen; picture-in-picture' "
            "allowfullscreen frameborder='0'></iframe>\n"
            "    <div id='fallback' class='overlay'>\n"
            "      <div>Не удалось воспроизвести видео внутри приложения.</div>\n"
            "      <div style='margin-top:8px'>"
            "<a href='https://www.youtube.com/watch?v={2}' target='_blank' rel='noopener noreferrer'>"
            "Открыть на YouTube ↗</a></div>\n"
            "    </div>\n"
            "  </div>\n"
            "  <script>\n"
            "  (function(){{\n"
            "    var iframe = document.getElementById('player');\n"
            "    var loading = document.getElementById('loading');\n"
            "    var fallback = document.getElementById('fallback');\n"
            "    var loaded = false;\n"
            "    if (iframe) {{\n"
            "      iframe.onload = function(){{\n"
            "        loaded = true;\n"
            "        if (loading) loading.style.display = 'none';\n"
            "      }};\n"
            "      iframe.onerror = function(){{\n"
            "        if (loading) loading.style.display = 'none';\n"
            "        if (fallback) fallback.style.display = 'block';\n"
            "      }};\n"
            "    }}\n"
            "    setTimeout(function(){{\n"
            "      if (!loaded) {{\n"
            "        if (loading) loading.style.display = 'none';\n"
            "        if (fallback) fallback.style.display = 'block';\n"
            "      }}\n"
            "    }}, 8000);\n"
            "    window.onerror = function(){{\n"
            "      if (loading) loading.style.display = 'none';\n"
            "      if (fallback) fallback.style.display = 'block';\n"
            "      return true;\n"
            "    }};\n"
            "  }})();\n"
            "  </script>\n"
            "</body>\n"
            "</html>\n",
            embedUrl, safeTitle, safeId);

        return html;
    }

    String^ YouTubeService::ExternalUrl(String^ videoId) {
        String^ safeId = SanitizeVideoId(videoId);
        return "https://www.youtube.com/watch?v=" + safeId;
    }
}
