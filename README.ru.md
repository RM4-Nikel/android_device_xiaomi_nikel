# Xiaomi Redmi Note 4 (Nikel)

Дерево устройства для LineageOS 13.0 / Android 6.0.1, MediaTek MT6797.

| Репозиторий | Каталог |
| --- | --- |
| Device | `device/xiaomi/nikel` |
| Vendor | `vendor/xiaomi/nikel` |
| Ядро | `kernel/xiaomi/nikel` |

Рабочая ветка всех трёх репозиториев — `cm-13.0`; предыдущие ветки разработки
сохранены как `cm-13.0-test` и `cm13-test`.
Шаблон manifest: [configs/manifest.xml](configs/manifest.xml).

## Сборка

Нужны окружение Android 6, Java 8 и AArch64 GCC 4.9. После размещения
исходников и применения необходимых патчей из [patches/](patches/),
включая `build-kernel-absolute-output.patch` для `build/`:

```sh
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j4 bacon
```

Ядро собирается из исходников с `nikel_defconfig` в `Image.gz-dtb`.
Исходники MediaTek HAL находятся в [mtk/](mtk/). Для этого ядра sensors HAL
использует `NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME=true`. Tuning и метаданные
камеры B6 остаются стоковыми; OTP применяется в ядре.

Список vendor-файлов — [proprietary-blobs.txt](proprietary-blobs.txt).
Для извлечения и обновления правил используются `extract-files.sh` и
`setup-makefiles.sh`.

[English](README.md)

Обычные user-релизы подписываются собственными ключами Nikel; SELinux — Enforcing.
Базовые HAL из исходников включены в [mtk/hal-config.mk](mtk/hal-config.mk).
ZIP прошивки: [Releases](https://github.com/RM4-Nikel/android_device_xiaomi_nikel/releases).
