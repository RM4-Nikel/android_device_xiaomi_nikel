# Phone GPS probe

Run as the existing shell UID with its existing fine-location permission.
Compile against the CM13 API 23 android.jar with Java 8, dex the classes into a
JAR, push it to /data/local/tmp and run via CLASSPATH=... app_process /system/bin
org.nikel.gpsruntime.Probe <duration-ms>. No APK or permission grant is needed.

It reports GPS-start, satellites/SNR, fix count, coordinate validity, accuracy
and elapsed fix age; latitude/longitude/NMEA are not printed. It does not clear
aiding data, change location settings or request force-time injection. Requests
and listeners are removed before process exit. Looper.prepareMainLooper creates
a non-quittable queue: System.exit(0) is intentional after explicit cleanup.
The initial runtime-only helper used quitSafely and logged a probe-process
IllegalStateException after its result, without restarting system_server.

Raw Android logs may contain coordinates from stock mnld. Keep them private.
Delete only this probe's JAR from /data/local/tmp after testing.
