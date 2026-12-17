#!/usr/bin/env bash
# Сборка APK без Gradle: aapt2 -> javac -> d8 -> zipalign -> apksigner
# Нужно: JDK 11+ (javac), Android SDK с platforms;android-34 и build-tools;34.0.0
set -euo pipefail
cd "$(dirname "$0")"

SDK="${ANDROID_SDK:-$HOME/.local/opt/android-build/sdk}"
BT="$SDK/build-tools/34.0.0"
JAR="$SDK/platforms/android-34/android.jar"
KS="${DEBUG_KEYSTORE:-$HOME/.local/opt/android-build/debug.keystore}"
OUT=build
[ -f "$JAR" ] || { echo "Нет $JAR — установите Android SDK (см. README)"; exit 1; }

rm -rf "$OUT" && mkdir -p "$OUT/gen" "$OUT/classes"
python3 make_assets.py

"$BT/aapt2" compile --dir res -o "$OUT/res.zip"
"$BT/aapt2" link -o "$OUT/base.apk" -I "$JAR" --manifest AndroidManifest.xml \
  -A assets "$OUT/res.zip" --java "$OUT/gen" --min-sdk-version 26 --target-sdk-version 34

javac --release 11 -encoding UTF-8 -classpath "$JAR" -d "$OUT/classes" \
  $(find src "$OUT/gen" -name '*.java')
"$BT/d8" --release --lib "$JAR" --min-api 26 --output "$OUT" $(find "$OUT/classes" -name '*.class')

cp "$OUT/base.apk" "$OUT/unsigned.apk"
(cd "$OUT" && zip -q -j unsigned.apk classes.dex)
"$BT/zipalign" -f -p 4 "$OUT/unsigned.apk" "$OUT/aligned.apk"

if [ ! -f "$KS" ]; then
  mkdir -p "$(dirname "$KS")"
  keytool -genkeypair -keystore "$KS" -storepass android -keypass android -alias androiddebugkey \
    -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Android Debug,O=Android,C=US" >/dev/null
fi
"$BT/apksigner" sign --ks "$KS" --ks-pass pass:android --key-pass pass:android \
  --out "$OUT/ir-tester.apk" "$OUT/aligned.apk"
echo "Готово: android/$OUT/ir-tester.apk  (установка: adb install -r android/$OUT/ir-tester.apk)"
