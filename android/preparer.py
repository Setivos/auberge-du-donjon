"""Prépare le projet Android de L'Auberge du Donjon à partir du modèle fourni avec SDL2.

    python3 android/preparer.py <dossier SDL2> <dossier de sortie> <numéro de version>

Le résultat se compile avec « ./gradlew assembleDebug » (fait par GitHub Actions).
Le jeu embarque son contenu dans l'APK (assets/contenu) ; au lancement, il prend sur le NAS ce qui a changé
(source/nas.h : HTTP par AubergeActivity.httpGet, en Java).
La clé de signature n'est JAMAIS dans le dépôt : android/debug.keystore est posée par GitHub Actions, depuis le secret
CLE_ANDROID s'il existe (alors les mises à jour s'installent par-dessus), sinon une clé d'essai faite sur le moment.
"""
import os, re, shutil, sys
from PIL import Image

ICI = os.path.dirname(os.path.abspath(__file__))
RACINE = os.path.dirname(ICI)
sdl, out, version = sys.argv[1], sys.argv[2], int(sys.argv[3]) if len(sys.argv) > 3 else 1
NAS = os.environ.get('NAS_ADRESSE', '')      # l'adresse du serveur (variable du dépôt), jamais écrite dans le code
ndk = os.environ.get('NDK_VERSION', '')

if os.path.exists(out):
    shutil.rmtree(out)
shutil.copytree(os.path.join(sdl, 'android-project'), out)
app = os.path.join(out, 'app')

d = os.path.join(app, 'jni', 'SDL')
os.makedirs(d)
for n in ('src', 'include'):
    shutil.copytree(os.path.join(sdl, n), os.path.join(d, n))
shutil.copy(os.path.join(sdl, 'Android.mk'), d)

src = os.path.join(app, 'jni', 'src')
shutil.rmtree(src)
os.makedirs(src)
for dossier in ('source', 'include'):
    shutil.copytree(os.path.join(RACINE, dossier), src, dirs_exist_ok=True)
open(os.path.join(src, 'Android.mk'), 'w').write('''LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := main
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../SDL/include $(LOCAL_PATH)
LOCAL_SRC_FILES := main.c
LOCAL_SHARED_LIBRARIES := SDL2
LOCAL_CFLAGS := -O2 -Wno-unused-function -DAUBERGE_BUILD=%d%s
LOCAL_LDLIBS := -lGLESv1_CM -lGLESv2 -llog -landroid -lm
include $(BUILD_SHARED_LIBRARY)
''' % (version, r' -DNAS_DEFAUT=\"%s\"' % NAS if NAS else ''))
p = os.path.join(app, 'jni', 'Application.mk')
s = open(p).read()
s = re.sub(r'APP_ABI\s*:=.*', 'APP_ABI := armeabi-v7a arm64-v8a', s)
s = re.sub(r'APP_PLATFORM\s*=.*', 'APP_PLATFORM=android-21', s)
open(p, 'w').write(s)

# le contenu dans les assets
shutil.copytree(os.path.join(RACINE, 'contenu'), os.path.join(app, 'src', 'main', 'assets', 'contenu'))

# l'activité Java (le téléchargement depuis le NAS)
jd = os.path.join(app, 'src', 'main', 'java', 'fr', 'setivos', 'auberge')
os.makedirs(jd)
for n in ('AubergeActivity.java',):
    shutil.copy(os.path.join(ICI, 'java', 'fr', 'setivos', 'auberge', n), jd)

p = os.path.join(app, 'src', 'main', 'AndroidManifest.xml')
s = open(p).read()
assert 'android:name="SDLActivity"' in s
s = s.replace('android:name="SDLActivity"', 'android:name="fr.setivos.auberge.AubergeActivity"\n            android:screenOrientation="sensorLandscape"', 1)
if 'android.permission.INTERNET' not in s:
    s = s.replace('<uses-permission android:name="android.permission.VIBRATE" />',
                  '<uses-permission android:name="android.permission.VIBRATE" />\n    <uses-permission android:name="android.permission.INTERNET" />')
assert 'android.permission.INTERNET' in s
s = s.replace('android:hardwareAccelerated="true"', 'android:hardwareAccelerated="true"\n        android:usesCleartextTraffic="true"')   # le NAS en http://
assert 'usesCleartextTraffic' in s
open(p, 'w').write(s)
p = os.path.join(app, 'src', 'main', 'res', 'values', 'strings.xml')
s = open(p).read()
s = re.sub(r'(<string name="app_name">)[^<]*(</string>)', r"\1L\\'Auberge du Donjon\2", s)
open(p, 'w').write(s)

p = os.path.join(app, 'build.gradle')
s = open(p).read()
s = s.replace('minSdkVersion 19', 'minSdkVersion 21\n        applicationId "fr.setivos.auberge"')
s = s.replace('versionCode 1', 'versionCode %d' % version).replace('versionName "1.0"', 'versionName "0.1.%d"' % version)
s = s.replace('arguments "APP_PLATFORM=android-19"', 'arguments "APP_PLATFORM=android-21"')
s = s.replace("abiFilters 'armeabi-v7a', 'arm64-v8a', 'x86', 'x86_64'", "abiFilters 'armeabi-v7a', 'arm64-v8a'")
signature = '''    signingConfigs {
        debug {
            storeFile file("debug.keystore")
            storePassword "android"
            keyAlias "androiddebugkey"
            keyPassword "android"
        }
    }
'''
if ndk:
    signature = '    ndkVersion "%s"\n' % ndk + signature
s = s.replace('    buildTypes {', signature + '    buildTypes {', 1)
assert 'applicationId' in s and 'signingConfigs' in s
open(p, 'w').write(s)
shutil.copy(os.path.join(ICI, 'debug.keystore'), os.path.join(app, 'debug.keystore'))

ico = Image.open(os.path.join(RACINE, 'icon.png')).convert('RGBA')
for nom, t in (('mdpi', 48), ('hdpi', 72), ('xhdpi', 96), ('xxhdpi', 144), ('xxxhdpi', 192)):
    ico.resize((t, t), Image.LANCZOS).save(os.path.join(app, 'src', 'main', 'res', 'mipmap-' + nom, 'ic_launcher.png'))
# à partir d'Android 8, le téléphone découpe lui-même la forme : l'image entière en fond, rien devant
large, res = Image.open(os.path.join(RACINE, 'icon-large.png')).convert('RGB'), os.path.join(app, 'src', 'main', 'res')
for nom, t in (('mdpi', 108), ('hdpi', 162), ('xhdpi', 216), ('xxhdpi', 324), ('xxxhdpi', 432)):
    large.resize((t, t), Image.LANCZOS).save(os.path.join(res, 'mipmap-' + nom, 'ic_launcher_fond.png'))
os.makedirs(os.path.join(res, 'mipmap-anydpi-v26'), exist_ok=True)
open(os.path.join(res, 'mipmap-anydpi-v26', 'ic_launcher.xml'), 'w').write('''<?xml version="1.0" encoding="utf-8"?>
<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">
    <background android:drawable="@mipmap/ic_launcher_fond" />
    <foreground android:drawable="@android:color/transparent" />
</adaptive-icon>
''')
print('projet Android prêt dans', out)
