#include "platform.h"
#include "html_page.h"

namespace api_ca2
{

   void html_page::append_styles(string & strHtml)
   {
      ::user::html::page::append_styles(strHtml);
   }

   void html_page::append_document_start(
      string & strHtml,
      const ::scoped_string & scopedstrTitle,
      const ::scoped_string & scopedstrBrand)
   {
      ::user::html::page::append_document_start(strHtml, scopedstrTitle, scopedstrBrand);
   }

   void html_page::append_title(
      string & strHtml,
      const ::scoped_string & scopedstrEyebrow,
      const ::scoped_string & scopedstrHeading,
      const ::scoped_string & scopedstrSubtitle)
   {
      ::user::html::page::append_title(strHtml, scopedstrEyebrow, scopedstrHeading, scopedstrSubtitle);
   }

   void html_page::append_paragraph(string & strHtml, const ::scoped_string & scopedstrText)
   {
      ::user::html::page::append_paragraph(strHtml, scopedstrText);
   }

   void html_page::append_status(
      string & strHtml, const ::scoped_string & scopedstrLabel, bool bSuccess)
   {
      ::user::html::page::append_status(strHtml, scopedstrLabel, bSuccess);
   }

   void html_page::append_footer(string & strHtml)
   {
      ::user::html::page::append_footer(strHtml, "You may close this page and return to the application.");
   }

   void html_page::append_document_end(string & strHtml)
   {
      ::user::html::page::append_document_end(strHtml);
   }

   string html_page::message_page(
      const ::scoped_string & scopedstrTitle,
      const ::scoped_string & scopedstrEyebrow,
      const ::scoped_string & scopedstrHeading,
      const ::scoped_string & scopedstrMessage,
      const ::scoped_string & scopedstrDetail,
      bool bSuccess,
      const ::scoped_string & scopedstrAppId,
      const ::scoped_string & scopedstrAppName,
      const ::scoped_string & scopedstrIcon)
   {
      return ::user::html::page::branded_message_page(
         scopedstrTitle, scopedstrEyebrow, scopedstrHeading, scopedstrMessage,
         scopedstrDetail, bSuccess, scopedstrAppId, scopedstrAppName, scopedstrIcon);
   }


   string html_page::landing_page(
      const ::scoped_string & scopedstrAppId,
      const ::scoped_string & scopedstrAppName,
      const ::scoped_string & scopedstrIcon,
      const ::scoped_string & scopedstrAppState,
      const ::scoped_string & scopedstrStatusPath,
      const ::scoped_string & scopedstrClosedPath,
      const ::scoped_string & scopedstrFallbackUrl)
   {
      string strHtml;
      append_document_start(strHtml, "Sign in to ca2");

      strHtml +=
         "<style>"
         "@keyframes auth-spin{to{transform:rotate(360deg)}}"
         ".auth-spinner{display:inline-block;width:14px;height:14px;border-radius:50%;"
         "border:2px solid currentColor;border-top-color:transparent;animation:auth-spin .85s linear infinite;flex-shrink:0}"
         ".auth-online-dot{display:inline-block;width:10px;height:10px;border-radius:50%;"
         "background:#16a34a;box-shadow:0 0 0 3px rgba(22,163,74,.22);flex-shrink:0}"
         ".status-online{color:#15803d!important;background:rgba(22,163,74,.12)!important}"
         ".status-connecting{color:#1d4ed8!important;background:rgba(37,99,235,.10)!important}"
         "@media (prefers-color-scheme:dark){"
         ".status-online{color:#4ade80!important;background:rgba(34,197,94,.16)!important}"
         ".status-connecting{color:#93c5fd!important;background:rgba(59,130,246,.18)!important}"
         "}"
         ".auth-actions{display:flex;flex-direction:column;gap:12px;margin:18px 0 8px}"
         ".auth-btn{display:flex;align-items:center;justify-content:center;gap:10px;padding:12px 18px;"
         "border-radius:10px;border:1px solid rgba(128,128,128,.35);text-decoration:none;"
         "font-weight:600;font-size:15px;cursor:pointer;transition:transform .08s ease,opacity .15s ease}"
         ".auth-btn:hover{opacity:.92}"
         ".auth-btn:active{transform:scale(.99)}"
         ".auth-btn-primary{background:#2563eb;color:#fff;border-color:#2563eb}"
         ".auth-btn-secondary{background:transparent;color:inherit}"
         ".auth-note{font-size:13px;opacity:.78;margin-top:10px}"
         ".auth-hidden{display:none!important}"
         "</style>";

      strHtml += "<div class=\"application-header\">";
      if (scopedstrIcon.has_character())
      {
         strHtml += "<img width=\"48\" height=\"48\" alt=\"\" src=\"data:image/png;base64,";
         strHtml += escape(scopedstrIcon);
         strHtml += "\">";
      }
      strHtml += "<span class=\"application-id\">" + escape(scopedstrAppId) + "</span>";
      strHtml += "<span class=\"application-name\">" + escape(scopedstrAppName) + "</span></div>";

      append_title(strHtml, "ca2 account", "Sign in to continue",
         "Keep this tab open while signing in so the application does not open another tab.");

      strHtml += "<div class=\"card-body\">";
      strHtml += "<p id=\"auth-status\" class=\"status status-connecting\">"
                 "<span id=\"auth-indicator\" class=\"auth-spinner\" aria-hidden=\"true\"></span>"
                 "<span id=\"auth-status-text\">Connecting to ca2.site...</span></p>";
      strHtml += "<p id=\"auth-message\" class=\"message\">Checking ca2.site availability and sign-in options...</p>";
      strHtml += "<div id=\"auth-providers\" class=\"auth-actions\"></div>";
      strHtml += "<div id=\"auth-offline\" class=\"auth-actions auth-hidden\">";
      strHtml += "<button id=\"auth-retry-btn\" type=\"button\" class=\"auth-btn auth-btn-secondary\">Retry now</button>";
      strHtml += "</div>";
      strHtml += "<p id=\"auth-note\" class=\"auth-note auth-hidden\"></p>";
      strHtml += "</div>";

      append_footer(strHtml);

      strHtml += "<script>(function(){\n";
      strHtml += "var statusUrl=" + ::payload(::string(scopedstrStatusPath)).get_network_payload() + ";\n";
      strHtml += "var closedUrl=" + ::payload(::string(scopedstrClosedPath)).get_network_payload() + ";\n";
      strHtml += "var appState=" + ::payload(::string(scopedstrAppState)).get_network_payload() + ";\n";
      strHtml += "var fallbackUrl=" + ::payload(::string(scopedstrFallbackUrl)).get_network_payload() + ";\n";
      strHtml +=
         "var statusEl=document.getElementById('auth-status');\n"
         "var indicatorEl=document.getElementById('auth-indicator');\n"
         "var statusTextEl=document.getElementById('auth-status-text');\n"
         "var messageEl=document.getElementById('auth-message');\n"
         "var providersEl=document.getElementById('auth-providers');\n"
         "var offlineEl=document.getElementById('auth-offline');\n"
         "var retryBtn=document.getElementById('auth-retry-btn');\n"
         "var noteEl=document.getElementById('auth-note');\n"
         "var navigatingToProvider=false;\n"
         "var stopped=false;\n"
         "var lastRenderedKey='';\n"
         "var localFailures=0;\n"
         "function setIndicator(mode){\n"
         "  statusEl.classList.remove('status-failure','status-online','status-connecting');\n"
         "  indicatorEl.className='';\n"
         "  if(mode==='online'){statusEl.classList.add('status-online');indicatorEl.className='auth-online-dot';}\n"
         "  else if(mode==='spinner'){statusEl.classList.add('status-connecting');indicatorEl.className='auth-spinner';}\n"
         "  else if(mode==='error'){statusEl.classList.add('status-failure');indicatorEl.className='status-dot';}\n"
         "  else{indicatorEl.className='status-dot';}\n"
         "}\n"
         "function markNavigating(){navigatingToProvider=true;if(navigator.sendBeacon){navigator.sendBeacon(closedUrl+'?appstate='+encodeURIComponent(appState)+'&navigated=1');}}\n"
         "function renderProviders(list,accountUrl){\n"
         "  var key=JSON.stringify(list||[])+'|'+(accountUrl||'');\n"
         "  if(key===lastRenderedKey)return;\n"
         "  lastRenderedKey=key;\n"
         "  providersEl.innerHTML='';\n"
         "  if(list&&list.length){\n"
         "    for(var i=0;i<list.length;i++){\n"
         "      var p=list[i];\n"
         "      if(!p||!p.url)continue;\n"
         "      var a=document.createElement('a');\n"
         "      a.className='auth-btn '+(i===0?'auth-btn-primary':'auth-btn-secondary');\n"
         "      a.href=p.url;\n"
         "      a.textContent=p.label||('Sign in with '+(p.id||'ca2'));\n"
         "      a.addEventListener('click',markNavigating);\n"
         "      providersEl.appendChild(a);\n"
         "    }\n"
         "  }else{\n"
         "    var a=document.createElement('a');\n"
         "    a.className='auth-btn auth-btn-primary';\n"
         "    a.href=accountUrl||fallbackUrl;\n"
         "    a.textContent='Continue to ca2.site sign-in';\n"
         "    a.addEventListener('click',markNavigating);\n"
         "    providersEl.appendChild(a);\n"
         "  }\n"
         "  if(list&&list.length>1){\n"
         "    noteEl.textContent='Google and Microsoft sign-ins use separate ca2 accounts and storage.';\n"
         "    noteEl.classList.remove('auth-hidden');\n"
         "  }else{\n"
         "    noteEl.classList.add('auth-hidden');\n"
         "  }\n"
         "}\n"
         "function applyState(data){\n"
         "  if(!data)return;\n"
         "  var st=data.status||'checking';\n"
         "  if(st==='ready'){\n"
         "    setIndicator('online');\n"
         "    statusTextEl.textContent='ca2.site is online';\n"
         "    messageEl.textContent=data.message||'Choose a sign-in provider to continue.';\n"
         "    offlineEl.classList.add('auth-hidden');\n"
         "    renderProviders(data.providers,data.account_url);\n"
         "  }else if(st==='offline'){\n"
         "    setIndicator('spinner');\n"
         "    statusTextEl.textContent='Waiting for ca2.site...';\n"
         "    messageEl.textContent=data.message||'ca2.site is currently unavailable. Retrying automatically...';\n"
         "    lastRenderedKey='';providersEl.innerHTML='';\n"
         "    offlineEl.classList.remove('auth-hidden');\n"
         "    noteEl.classList.add('auth-hidden');\n"
         "  }else if(st==='authenticated'){\n"
         "    stopped=true;\n"
         "    setIndicator('online');\n"
         "    statusTextEl.textContent='Completed';\n"
         "    messageEl.textContent='Login successful. You can close this page and return to the application.';\n"
         "    providersEl.innerHTML='';offlineEl.classList.add('auth-hidden');noteEl.classList.add('auth-hidden');\n"
         "  }else if(st==='expired'){\n"
         "    stopped=true;\n"
         "    setIndicator('error');\n"
         "    statusTextEl.textContent='Session expired';\n"
         "    messageEl.textContent='This sign-in attempt is no longer active. Return to the application to start again.';\n"
         "    providersEl.innerHTML='';offlineEl.classList.add('auth-hidden');noteEl.classList.add('auth-hidden');\n"
         "  }else{\n"
         "    setIndicator('spinner');\n"
         "    statusTextEl.textContent='Connecting to ca2.site...';\n"
         "    messageEl.textContent=data.message||'Checking ca2.site availability and sign-in options...';\n"
         "    offlineEl.classList.add('auth-hidden');\n"
         "  }\n"
         "}\n"
         "function poll(forceRetry){\n"
         "  if(stopped)return;\n"
         "  var url=statusUrl+'?appstate='+encodeURIComponent(appState)+(forceRetry?'&retry=1':'');\n"
         "  fetch(url,{mode:'same-origin',cache:'no-store'}).then(function(r){\n"
         "    if(!r.ok)throw new Error('HTTP '+r.status);\n"
         "    return r.json();\n"
         "  }).then(function(data){\n"
         "    localFailures=0;\n"
         "    applyState(data);\n"
         "  }).catch(function(){\n"
         "    localFailures++;\n"
         "    if(localFailures>=3){\n"
         "      setIndicator('error');\n"
         "      statusTextEl.textContent='Application disconnected';\n"
         "      messageEl.textContent='Could not reach the local application. Retrying...';\n"
         "      lastRenderedKey='';providersEl.innerHTML='';offlineEl.classList.add('auth-hidden');noteEl.classList.add('auth-hidden');\n"
         "    }\n"
         "  });\n"
         "}\n"
         "retryBtn.addEventListener('click',function(){setIndicator('spinner');statusTextEl.textContent='Retrying ca2.site...';poll(true);});\n"
         "window.addEventListener('pagehide',function(){\n"
         "  if(!navigatingToProvider&&!stopped&&navigator.sendBeacon){\n"
         "    navigator.sendBeacon(closedUrl+'?appstate='+encodeURIComponent(appState));\n"
         "  }\n"
         "});\n"
         "poll(false);\n"
         "setInterval(function(){poll(false);},3000);\n"
         "})();</script>";

      append_document_end(strHtml);
      return strHtml;
   }

} // namespace api_ca2