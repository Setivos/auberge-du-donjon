package fr.setivos.auberge;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;


import org.libsdl.app.SDLActivity;

/** Activité du jeu : celle de SDL, plus un téléchargement HTTP appelé depuis le code C (plat.h, httpRequete). */
public class AubergeActivity extends SDLActivity {
    /** « Quitter » de l'écran titre : le processus se ferme aussi, sinon le jeu rouvert retrouverait les variables de la partie d'avant. */
    @Override
    protected void onDestroy() {
        super.onDestroy();
        if (isFinishing()) System.exit(0);
    }

    /** GET : renvoie la réponse si le serveur répond 2xx, sinon null. */
    public static byte[] httpGet(String adresse, int delaiSecondes) {
        HttpURLConnection c = null;
        try {
            c = (HttpURLConnection) new URL(adresse).openConnection();
            c.setConnectTimeout(Math.min(delaiSecondes, 4) * 1000);
            c.setReadTimeout(delaiSecondes * 1000);
            c.setUseCaches(false);
            c.setRequestProperty("User-Agent", "AubergeDuDonjon/0.1");
            int code = c.getResponseCode();
            if (code < 200 || code >= 300) return null;
            InputStream in = c.getInputStream();
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] tampon = new byte[16384];
            int n;
            while ((n = in.read(tampon)) > 0) out.write(tampon, 0, n);
            in.close();
            return out.toByteArray();
        } catch (Throwable e) {
            return null;
        } finally {
            if (c != null) c.disconnect();
        }
    }

    /** POST d'un corps JSON : renvoie la réponse si le serveur répond 2xx, sinon null. */
    public static byte[] httpPost(String adresse, byte[] corps, int delaiSecondes) {
        HttpURLConnection c = null;
        try {
            c = (HttpURLConnection) new URL(adresse).openConnection();
            c.setConnectTimeout(Math.min(delaiSecondes, 4) * 1000);
            c.setReadTimeout(delaiSecondes * 1000);
            c.setUseCaches(false);
            c.setDoOutput(true);
            c.setRequestMethod("POST");
            c.setRequestProperty("User-Agent", "AubergeDuDonjon/0.1");
            c.setRequestProperty("Content-Type", "application/json");
            c.setFixedLengthStreamingMode(corps.length);
            OutputStream o = c.getOutputStream();
            o.write(corps);
            o.close();
            int code = c.getResponseCode();
            if (code < 200 || code >= 300) return null;
            InputStream in = c.getInputStream();
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] tampon = new byte[16384];
            int n;
            while ((n = in.read(tampon)) > 0) out.write(tampon, 0, n);
            in.close();
            return out.toByteArray();
        } catch (Throwable e) {
            return null;
        } finally {
            if (c != null) c.disconnect();
        }
    }
}
