# Google Play pre-production checklist

Status: key ownership was verified in Play Console with `com.orbiscreen.android` and certificate
`E0:46:38:C9:25:99:C3:BA:19:B0:A0:7E:C1:79:14:7C:5A:79:8D:6A:F7:BF:4B:67:CD:B2:4D:95:9D:35:7B:EE`.
The Play upload bundle is built and signed with that key.

## Upload

- Bundle: `~/Downloads/orbiscreen-0.49.2-store-release.aab`
- SHA-256: `4a40fcb145431742cf06b36756324eaea4c9a0ac745d0188af12514b53b08262`
- Package: `com.orbiscreen.android`, versionName `0.49.2`, versionCode `234`
- Flavor: `store` (`SELF_UPDATE=false`; it removes the install-packages permission)
- The bundle intentionally does not contain the `adi-registration.properties` verification token.

In Play Console, open **Testing > Internal testing > Create new release**, upload the bundle,
use `fastlane/metadata/android/en-US/changelogs/234.txt` for the release notes, save, review, and
start the internal rollout. Add the tester list and copy the opt-in URL.

If an internal release already uses versionCode 234, bump the version before rebuilding; Play
rejects duplicate or lower version codes.

## App access (copy this text)

```
No account or login is required. Orbiscreen is a client for the user's own Linux desktop and
cannot run standalone.

Review steps:
1. On a Linux machine, install the Orbiscreen host from
   https://github.com/shadow-x78/orbiscreen/releases/tag/v0.49.2 (AppImage, package, or source),
   then run: orbiscreen start
2. Connect the Android device to the same LAN, or connect it over USB.
3. Open Orbiscreen, tap the discovered host, and approve the pairing prompt on the Linux host.
4. Select the virtual display. The desktop appears on Android with touch, keyboard, and stylus
   input sent back to the host.

A 30-second demonstration: https://orbiscreen.com/orbiscreen-promo-en.mp4

The Android app is the display client; the Linux host daemon and control panel are installed
separately.
```

## App content answers

- Privacy policy: `https://orbiscreen.com/privacy`
- Ads: **No**
- App access: use the text above.
- Content rating: **Utility / Productivity**; answer **No** to violence, scary content, sexual
  content, nudity, bad language, controlled substances, gambling, user-generated content shared
  with others, location sharing, personal-information sharing, digital purchases, and unrestricted
  web access. Expected rating: Everyone / PEGI 3.
- Target audience: **13+** (13-15, 16-17, 18+). Not designed for children; do not opt into the
  Families program.
- News app: **No**
- COVID-19 contact tracing or status: **No**
- Government app: **No**
- Financial features: **No**
- Health features: **No**
- Advertising ID: **No**
- App is a game: **No**
- In-app purchases: **No**

## Data safety

Answer **No** to collecting or sharing required user data. Orbiscreen has no account, no analytics,
no crash SDK, no ads, and no project server.

The one sensitive local path is the optional **Host microphone** setting: it is off by default,
asks for `RECORD_AUDIO` only when enabled, and streams the device microphone to the user's paired
Linux host over USB. It is not sent to the developer or a third party, is not stored by the app,
and is not used for advertising or analytics. This is disclosed in the privacy policy. If Play's
reviewer treats the user-controlled USB stream as collection, declare **Audio > App functionality,
optional, processed ephemerally, not shared**; the app stores no audio.

No account deletion flow is needed because there is no account and no server-side user data.

## Store listing

- App name, short description and full description:
  `fastlane/metadata/android/en-US/title.txt`, `short_description.txt`, `full_description.txt`
- Icon: `fastlane/metadata/android/en-US/images/icon.png` (512x512, 8-bit RGBA / 32-bit PNG)
- Feature graphic: `fastlane/metadata/android/en-US/images/featureGraphic.png` (1024x500)
- Phone screenshots: `fastlane/metadata/android/en-US/images/phoneScreenshots/1.png` and `2.png`
  (1080x1920)
- Default listing language: English (United States). Add Arabic metadata separately if desired.
- Category: **Tools** (Productivity is a reasonable alternative).
- Contact email: `shadow-x7@red-shadows-rs.com`
- Website: `https://orbiscreen.com`
- Privacy policy: `https://orbiscreen.com/privacy`
- The internal-test build currently shows `com.orbiscreen.android (unreviewed)` until the store
  listing/App content review completes; this is expected for a new app.

When installing the Play internal-test build on a device that has the GitHub/debug APK, uninstall
`com.orbiscreen.android` first: the debug build is signed with the debug key, while the Play build
uses the upload/app-signing identity. Local app data is removed by the uninstall.

## Play App Signing

The uploaded bundle is signed with the existing key whose SHA-256 is
`E0:46:38:C9:25:99:C3:BA:19:B0:A0:7E:C1:79:14:7C:5A:79:8D:6A:F7:BF:4B:67:CD:B2:4D:95:9D:35:7B:EE`.

To keep the Play and GitHub/F-Droid builds on the same signing identity, enroll Play App Signing
using the **existing app signing key**, not a newly generated key. The local keystore is
`~/.orbiscreen/signing/orbiscreen-release.keystore` with alias `orbiscreen`; use the existing
password files, never commit or print them. If Play Console already shows a different app signing
certificate under **App integrity > App signing**, stop: the current AAB will be rejected or will
produce a different Play signature. Align the app signing/upload key first.

## Production caveats

- Internal testing does not require a public demo host, but production review may reject a
  companion app that cannot run standalone unless the supplied Linux-host instructions are
  accepted. Provide the video and steps above; consider a reviewer-accessible host only if Google
  asks for one.
- The app targets SDK 36 and does not request `REQUEST_INSTALL_PACKAGES` in the store flavor.
- Run `node scripts/gen-metainfo.mjs --check`, `scripts/check-versions.sh` and the Android
  `lintGithubDebug` task before changing the bundle.
