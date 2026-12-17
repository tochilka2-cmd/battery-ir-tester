package local.irtester;

import android.app.Activity;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;
import android.content.Intent;
import android.graphics.Color;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;
import android.net.wifi.WifiNetworkSpecifier;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.provider.Settings;
import android.view.WindowManager;
import android.webkit.JavascriptInterface;
import android.webkit.WebChromeClient;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import android.widget.Toast;

import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/**
 * Приложение тестера: WebView со страницей из assets (та же, что отдаёт плата).
 *
 * Мост для страницы (window.Android):
 *   request(id, url, method) -> ответ в window.__br(id, httpCode, body); httpCode 0 — нет связи
 *   reconnect()              -> заново искать сеть платы
 *   wifiSettings()           -> открыть настройки Wi-Fi (Android ниже 10)
 *   copy(text)               -> в буфер обмена
 * Состояние сети приходит в window.onNet(s): search | on | lost | fail | old.
 *
 * Android 10+: подключаемся к «IR-Tester» через WifiNetworkSpecifier — сеть только
 * для приложения, интернет телефона не трогаем. onStop отпускает сеть. Запросы
 * идут через network.openConnection(), а не через сеть WebView.
 */
public class MainActivity extends Activity {
    static final String SSID = "IR-Tester";
    static final String PASS = "18650test";
    static final String BOARD = "http://192.168.4.1";

    private WebView web;
    private ConnectivityManager cm;
    private ConnectivityManager.NetworkCallback callback;
    private volatile Network network;
    private final Handler ui = new Handler(Looper.getMainLooper());
    private final ExecutorService pool = Executors.newFixedThreadPool(2);
    private String netState = "search";

    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        getWindow().setStatusBarColor(Color.BLACK);
        getWindow().setNavigationBarColor(Color.parseColor("#010502"));
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        cm = (ConnectivityManager) getSystemService(Context.CONNECTIVITY_SERVICE);

        web = new WebView(this);
        web.setBackgroundColor(Color.BLACK);
        WebSettings s = web.getSettings();
        s.setJavaScriptEnabled(true);
        s.setDomStorageEnabled(true);
        s.setAllowFileAccess(true);
        s.setMediaPlaybackRequiresUserGesture(false);
        web.setWebChromeClient(new WebChromeClient());
        web.setWebViewClient(new WebViewClient() {
            @Override public void onPageFinished(WebView v, String url) { status(netState); }  // страница могла не успеть
        });
        web.addJavascriptInterface(new Bridge(), "Android");
        setContentView(web);
        web.loadUrl("file:///android_asset/index.html");
    }

    @Override
    protected void onStart() {
        super.onStart();
        connect();
    }

    @Override
    protected void onStop() {
        super.onStop();
        disconnect();
    }

    @Override
    protected void onDestroy() {
        pool.shutdownNow();
        web.destroy();
        super.onDestroy();
    }

    @Override
    public void onBackPressed() {
        finish();
    }

    // ---------- сеть платы ----------
    private void connect() {
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.Q) {
            status("old");   // старый Android: подключаться к IR-Tester вручную
            return;
        }
        if (callback != null) return;
        WifiNetworkSpecifier spec = new WifiNetworkSpecifier.Builder()
                .setSsid(SSID)
                .setWpa2Passphrase(PASS)
                .build();
        NetworkRequest req = new NetworkRequest.Builder()
                .addTransportType(NetworkCapabilities.TRANSPORT_WIFI)
                .removeCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
                .setNetworkSpecifier(spec)
                .build();
        callback = new ConnectivityManager.NetworkCallback() {
            @Override public void onAvailable(Network n) { network = n; status("on"); }
            @Override public void onLost(Network n) { network = null; status("lost"); }
            @Override public void onUnavailable() { network = null; callback = null; status("fail"); }
        };
        status("search");
        try {
            cm.requestNetwork(req, callback, 40000);
        } catch (Exception e) {
            callback = null;
            status("fail");
        }
    }

    private void disconnect() {
        if (callback != null) {
            try { cm.unregisterNetworkCallback(callback); } catch (Exception ignored) { }
            callback = null;
        }
        network = null;
    }

    private void status(String s) {
        netState = s;
        ui.post(() -> web.evaluateJavascript("window.onNet&&onNet('" + s + "')", null));
    }

    // ---------- мост для страницы ----------
    class Bridge {
        @JavascriptInterface
        public void request(final int id, final String url, final String method) {
            pool.execute(() -> {
                int code = 0;
                String body = "";
                try {
                    URL u = new URL(BOARD + url);
                    Network n = network;
                    HttpURLConnection c;
                    if (n != null) c = (HttpURLConnection) n.openConnection(u);
                    else if (Build.VERSION.SDK_INT < Build.VERSION_CODES.Q) c = (HttpURLConnection) u.openConnection();
                    else throw new IllegalStateException("нет сети платы");
                    c.setRequestMethod("POST".equalsIgnoreCase(method) ? "POST" : "GET");
                    c.setConnectTimeout(3000);
                    c.setReadTimeout(6000);
                    c.setUseCaches(false);
                    if ("POST".equalsIgnoreCase(method)) {
                        c.setDoOutput(true);
                        c.getOutputStream().close();
                    }
                    code = c.getResponseCode();
                    InputStream in = code < 400 ? c.getInputStream() : c.getErrorStream();
                    if (in != null) body = readAll(in);
                    c.disconnect();
                } catch (Exception e) {
                    code = 0;
                    body = "";
                }
                final String js = "window.__br&&__br(" + id + "," + code + "," + JSONObject.quote(body) + ")";
                ui.post(() -> web.evaluateJavascript(js, null));
            });
        }

        @JavascriptInterface
        public void reconnect() {
            ui.post(() -> { disconnect(); connect(); });
        }

        @JavascriptInterface
        public void wifiSettings() {
            ui.post(() -> startActivity(new Intent(Settings.ACTION_WIFI_SETTINGS)));
        }

        @JavascriptInterface
        public void copy(final String text) {
            ui.post(() -> {
                ClipboardManager cb = (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
                cb.setPrimaryClip(ClipData.newPlainText("IR тестер", text));
                Toast.makeText(MainActivity.this, "CSV скопирован", Toast.LENGTH_SHORT).show();
            });
        }

        @JavascriptInterface
        public String status() {
            return netState;
        }
    }

    static String readAll(InputStream in) throws Exception {
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        byte[] buf = new byte[2048];
        int k;
        while ((k = in.read(buf)) > 0) out.write(buf, 0, k);
        in.close();
        return out.toString("UTF-8");
    }
}
