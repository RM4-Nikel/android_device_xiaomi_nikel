# Xiaomi Redmi Note 4 — Nikel

[English](README.md) | Русский

Дерево устройства для LineageOS 13.0 на Android 6.0.1, платформа MediaTek MT6797.
Продукт сборки — `lineage_nikel`, архитектуры — ARM64 и ARM32.
Дерево развивается поэтапно, с отдельными коммитами для подсистем.

2026-12-08 полный ZIP установлен через TWRP 3.2.1-1 без очистки Data.
Подтверждены загрузка, Wi-Fi 5 ГГц, интернет, LTE-регистрация и обычный звонок
со звуком в обе стороны без зависания после завершения. В журнале есть
подтверждения DSP и модема, без сбросов в записанном тесте.
[Отчёт установки ZIP](validation/2026-12-08-installed-zip.md).

Позже проверены предпросмотр, настройки, обычные фото, запись H.264/AAC
и воспроизведение видео. [Отчёт камеры](validation/2026-12-08-camera-video.md)
содержит необходимые патчи Camera2, Gallery2 и stagefright и порядок применения.
HDR и остальные режимы камеры/видео ещё требуют проверки.

FM, отпечаток, шифрование, слот 2, входящие/экстренные звонки,
Bluetooth/headset и длительная стабильность требуют отдельной проверки.

Пользовательская часть отпечатка включает FPC и Goodix. Готовое ядро в этом дереве
собрано с поддержкой Goodix. Для FPC потребуется соответствующая конфигурация ядра.
В вариантах `userdebug` и `eng` домены `mtk_daemon` и `fingerprintd` работают
в permissive для сбора отказов SELinux при первоначальном запуске.

## Структура

| Файл или каталог | Назначение |
|---|---|
| `BoardConfig.mk` | MT6797, ABI, параметры загрузочного образа и разделов |
| `lineage.mk`, `full_nikel.mk`, `device.mk` | Продукт, пакеты и установка файлов |
| `rootdir/` | Init-сервисы, fstab и права устройств |
| `configs/`, `audio/`, `gps/`, `wifi/` | Конфигурации подсистем |
| `overlay/` | Настройки ресурсов Android для Nikel |
| `sepolicy/` | Дополнения политики SELinux |
| `ril-cm13/` | Адаптер MediaTek RIL для API телефонии CM13 |
| `prebuilt/kernel-stock` | Проверенное стоковое ядро по умолчанию |
| `prebuilt/kernel` | Ядро из исходников для отдельных тестов |
| `proprietary-blobs.txt` | Список блобов, сгруппированный по подсистемам |
| `patches/` | Изменения платформы, необходимые этому дереву |
| `tools/` | Проверка vendor-файлов и загрузочного образа |

## Исходники и окружение

Дерево размещается в `device/xiaomi/nikel`, vendor — в `vendor/xiaomi/nikel`.
Для платформы используется ветка `cm-13.0`. Все команды ниже выполняются из корня
исходников LineageOS.

Для сборки используются JDK 8 и инструменты эпохи Android 6. Старым скриптам
Java-сборки нужен Python 2.7 под именем `python`. Скрипты из `tools/` запускаются
через Python 3 и используют `readelf`.

При проверке на современном Linux для legacy Jack понадобилась обёртка `curl`,
заменяющая аргумент `--no-proxy` на `--noproxy`. В текущем локальном окружении
обёртка и ссылка `python` на Python 2 находятся в
`/home/ma3axata/nikel-validation/python2-bin`. Этот каталог можно добавить в начало
`PATH` перед запуском Java-сборки.

По умолчанию используется `prebuilt/kernel-stock` из оригинального Boot MIUI
`V10.2.1.0.MBFMIXM`, проверенное с ramdisk LineageOS. Ядро из исходников
сохранено в `prebuilt/kernel`: коммит `70e2df0c7b9efa37b920a291ad6e32ac92d4ca98`,
`nikel_defconfig`, GCC 4.9 из ALPS. Блобы и аудиотаблицы — из того же стока.

Исходники ядра доступны в репозитории проекта.
[RM4-Nikel/android_kernel_xiaomi_nikel](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel)

## Патчи платформы

Для чистого дерева CM13 нужны следующие патчи. В текущем рабочем дереве они уже
применены. Перед применением к другой ревизии проверь каждый через `git apply --check`.

| Патч | Репозиторий | Назначение |
|---|---|---|
| `frameworks-base-locksettings-missing-credential.patch` | `frameworks/base` | Отказ проверки при отсутствующем credential вместо падения службы |
| `settings-active-credential-confirmation.patch` | `packages/apps/Settings` | Подтверждение существующей блокировки по активному credential, а не устаревшему типу |
| `system-core-mtk-init.patch` | `system/core` | Окружение MTK RIL и отключение запуска стандартного rild |
| `system-core-mtk-ril.patch` | `system/core` | Сетевые ioctl CCMNI для MediaTek RIL |
| `frameworks-av-camera-flip.patch` | `frameworks/av` | Символы `CameraParameters`, используемые стоковой камерой |
| `tinycompress-prebuilt-kernel.patch` | `external/tinycompress` | Использование UAPI-заголовков Bionic при готовом ядре Nikel |
| `tinyalsa-prebuilt-kernel.patch` | `external/tinyalsa` | Экспортированные UAPI-заголовки при готовом ядре Nikel |
| `vendor-cm-bundled-maven.patch` | `vendor/cm` | Использование Maven из исходников |
| `vendor-cm-maven-https.patch` | `vendor/cm` | HTTPS для Maven Central; применять после патча bundled Maven |

Например, из корня CM13 можно проверить и применить патч камеры.

```bash
git -C frameworks/av apply --check ../../device/xiaomi/nikel/patches/frameworks-av-camera-flip.patch
git -C frameworks/av apply ../../device/xiaomi/nikel/patches/frameworks-av-camera-flip.patch
```

## Работа с vendor

### Библиотеки MediaTek из ALPS

В локальном `hardware/mediatek` подготовлены исходники для следующих замен.
Они не входят в эти device/vendor репозитории; флаг ALPS требует их отдельно:

| Подсистема | Модули |
|---|---|
| Графика и память | `libgralloc_extra`, `libion_mtk`, `libm4u`, `libbwc`, `librrc`, `memtrack.mt6797`, `libmtk_mmutils` |
| Камера | `libcam.utils.cpuctrl`, `libcam_mmp` |
| OpenMAX | `libMtkOmxCore`, `libstagefrighthw` |
| Звук и FM | `libaudio_param_parser`, `libaudiosetting`, `libfmcust` |
| ANT и ИК | `libantradio`, `consumerir.mt6797` |
| Поиск в номеронабирателе | `libmtksqlite3_custom` |

`librrc` и `libmtksqlite3_custom` собираются для ARM32. Остальные
модули собираются для ARM32 и ARM64.
`libgralloc_extra` обращается к стоковому HAL `gralloc.mt6797.so`.
В `libion_mtk` функция `ion_alloc_camera` использует ID кучи 12, как в
стоковой библиотеке Nikel.

Обычная сборка использует стоковые копии. Для полной сборки с модулями ALPS
используй отдельный выходной каталог, чтобы исключить повторное использование
файлов от сборки со стоковыми библиотеками.

```bash
source build/envsetup.sh
lunch lineage_nikel-userdebug
OUT_DIR=out-nikel-alps NIKEL_BUILD_ALPS_LIBRARIES=true make -j8 bacon
```

Для отдельной проверки `libgralloc_extra` используй флаг
`NIKEL_BUILD_GRALLOC_EXTRA_FROM_SOURCE=true` и цели
`libgralloc_extra libgralloc_extra_32`.

Проверены сборка отдельных модулей и их динамические зависимости. Экспорты
совпадают со стоком с одним исключением: `libbwc` из ALPS, адаптированная
для CM13, не экспортирует внутреннюю запись MTK Xlog из `setProfile`.
Среди стоковых библиотек Nikel ссылок на неё нет. Полный ZIP для recovery
собран. В target-files проверены 32 библиотеки из исходников и 497 стоковых
файлов. Полный ZIP проверен на телефоне, см. отчёт выше.
`audio-compat.mk` сохраняет стоковые `libaudio_param_parser` и `libaudiosetting`
даже при включении остальных модулей ALPS.

Сохраняются стоковые реализации `lights.mt6797` (в ALPS только RGB-каналы),
`gps.mt6797` (другая реализация обмена с `mnld`), `libperfservicenative`
(нет `PerfServiceNative_reInit`), `libmrdump` (нет функций DRAM log) и
`libccci_util` (нет стоковых экспортов Xlog). `libmnl`, `libblisrc` и
`libspeech_enh_lib` поставляются в ALPS готовыми бинарниками.

| Стоковый HAL | Зависимость, которую нужно сохранить для Nikel |
|---|---|
| `camera.mt6797` | `libcameracustom` и настройки сенсоров, включая OV13853 и варианты S5K3L8. Эталонный ALPS-проект `nb6797_6c_m` использует другой набор сенсоров. |
| `audio.primary.mt6797` | NVRAM и бинарные зависимости обработки звука, включая `libspeech_enh_lib` и `libblisrc`. Стоковые XML включены в vendor. `libaudio_param_parser` из исходников выбирает набор `b6a` при `BoardID=3`. |
| `hwcomposer.mt6797` | Основная реализация HWC 1.5.0 в ALPS поставляется статическими ARM32 и ARM64 архивами из `vendor/nb/libs/mt6797_64`. Исходник `hwc.cpp` содержит обёртку. |

### Извлечение блобов

`proprietary-blobs.txt` содержит пути относительно `system/` стокового дампа.
Запись `source:destination` задаёт другое имя при установке. Общие зависимости
сгруппированы по основной роли. Назначение отдельных UUID-файлов Trustonic
пока требует уточнения.

Для извлечения файлов укажи каталог дампа, содержащий `system/`.

```bash
device/xiaomi/nikel/extract-files.sh /path/to/stock-dump
python3 device/xiaomi/nikel/tools/audit-vendor.py /path/to/stock-dump
```

Извлечение заменяет перечисленные файлы их стоковыми версиями. Аудит сравнивает
хеши со стоком и проверяет пути vendor-зависимостей ELF с учётом ABI.
Совместимость символов платформы и работу оборудования проверяют отдельно.

Для ручного добавления блоба дополни список, положи файл в соответствующий путь
под `vendor/xiaomi/nikel/proprietary/` и пересоздай makefile.

```bash
device/xiaomi/nikel/setup-makefiles.sh
git -C device/xiaomi/nikel diff
git -C vendor/xiaomi/nikel diff
git -C vendor/xiaomi/nikel status --short
```

`setup-makefiles.sh` сохраняет содержимое блобов. Намеренно изменённая библиотека
даст отличие хеша при сравнении со стоком. Изменения списка и vendor-файлов
фиксируются в соответствующих Git-репозиториях.

## Контрольная сборка

```bash
export LC_ALL=C
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j4 bootimage
python3 device/xiaomi/nikel/tools/verify-boot.py out/target/product/nikel/boot.img
```

Проверка образа сверяет заголовок Android, контрольную сумму, ядро, добавленный
DTB и необходимые файлы initramfs. Результат сборки находится в
`out/target/product/nikel/boot.img`.

FMRadio собирается отдельной целью после подготовки окружения Java-сборки.

```bash
make -j4 FMRadio
```

Полная сборка с тем же окружением Java 8, Python 2 и совместимым curl,
описанным выше:

```bash
make -j6 bacon
```

Результат: `out/target/product/nikel/lineage-13.0-*-UNOFFICIAL-nikel.zip`.
Проверенный ZIP: SHA-256
`3aeb7f2ede6783f3de16956d5cca5356d2c2d65f124e64d75c27874b20f54cc8`.
Проверены CRC ZIP, точное совпадение рабочего Boot, 177 файлов из восстановленного
System и обе OTA-контрольные суммы раздела. Установка пишет System и Boot,
не очищает Data и напрямую не прошивает recovery или заводские modem/NVRAM
разделы. Автообновление recovery оставлять выключенным для сохранения TWRP.
Сборка userdebug, ключи testkey. Проверено обновление рабочей установки;
чистая установка без существующих данных отдельно не проверялась.

Рабочая сборка использовала `OUT_DIR=out-nikel-alps` и
`NIKEL_BUILD_ALPS_LIBRARIES=true`. Сохранять вместе стоковый audio HAL,
Aurisys (библиотеку и параметры), SPM loader/firmware, права IPI и метки
свойств речи. Не использовать прежние диагностические варианты без звука.

Для сравнения с другим ядром можно задать `TARGET_PREBUILT_KERNEL` при сборке.
Ядро должно иметь формат gzip с добавленным DTB. Скрипт `verify-boot.py` сверяет
образ с `prebuilt/kernel-stock` по умолчанию; для другого ядра есть `--kernel`.

```bash
make -j4 bootimage TARGET_PREBUILT_KERNEL=/path/to/Image.gz-dtb
```

Размер раздела boot в стоковом scatter — 16 МиБ. Работу раздела `/data`,
существующего шифрования, загрузчика и аппаратных вариантов предстоит проверить
на устройстве.

Адаптер RIL и его исходный патч CCMNI взяты из дерева CoreXGT для CM13
с сохранением авторских заголовков. FMRadio используется из исходников CM13.
[CoreXGT Nikel cm-13.0](https://github.com/CoreXGT/android_device_xiaomi-nikel-lineage-14.1/tree/cm-13.0)

## Аппаратный вывод видео

Подтверждены аппаратный H.264-декодер и прямой вывод видеослоя через HWC:
1080p, в активном замере 53 кадра без пропусков.
[Отчёт аппаратного AVC/HWC](validation/2026-12-08-hardware-avc-hwc.md)
содержит патч native, флаги и ограничения. LiveDisplay теперь использует
аппаратный CCORR MT6797 и по умолчанию работает автоматически, сохраняя HWC.
[Проверка LiveDisplay](validation/2026-12-08-livedisplay.md). Другие программные
цветовые матрицы всё ещё отключают HWC, а Mali не умеет читать этот блочный
NV12. Программный рендерер сохранён как резервный вариант.
Позже проверены HEVC Main 8-bit и VP9 Profile 0: аппаратные декодеры и HWC
на 720p30 и 1080p30. [HEVC](validation/2026-12-08-hevc.md),
[VP9](validation/2026-12-08-vp9.md). Main10/HDR, VP9 Profile 2, 4K
и защищённое видео пока не проверены.

## Выбор сети LTE

Overlay TeleService включает пункты LTE, 3G и 2G в настройках мобильной сети.
LTE использует штатный режим LTE/GSM/WCDMA с переключением для звонков.
[Проверка меню на телефоне](validation/2026-12-08-lte-menu.md).

## Датчики

Восстановлены права MTK/Bosch HAL на устройства и sysfs датчиков. На телефоне
проверены события акселерометра, гироскопа, магнитометра и ориентации.
[Проверка датчиков и ограничения](validation/2026-12-08-sensors.md).

## Bluetooth

Восстановлены права STP-транспорта MTK и чтение NVRAM, добавлен A2DP audio HAL
CM13. На телефоне подтверждены сопряжение наушников, звук и микрофон при звонке,
а также мультимедийный звук.
[Проверка Bluetooth и ограничения](validation/2026-12-08-bluetooth.md).

## Запуск GPS

Восстановлены права управления питанием GPS и рабочие каталоги. Приёмник
запускается и передаёт спутники — до 6 в тесте внутри комнаты. Пользователь
подтвердил получение координат после примерно пяти минут у окна. Точность,
время контролируемого холодного старта и длительное сопровождение ещё не проверены.
[Проверка GPS](validation/2026-12-08-gps.md).

## Отпечаток пальца (Goodix)

Регистрация находится в «Экран блокировки → Отпечаток пальца». Исправлены доступ
Gatekeeper к TEE и обработка устаревших данных о типе блокировки; для сборки нужны
два патча credential из таблицы выше. Подтверждены создание PIN, отказ неверному
PIN, регистрация пальца и разблокировка после выключения экрана. Незарегистрированный
палец отклоняется. Проверен вариант Goodix (gdx), FPC пока не проверен.
[Проверка отпечатка и ограничения](validation/2026-12-08-fingerprint.md).

## Звонки и SMS с одной SIM

На SIM в слоте 1 подтверждены входящие звонки со звуком в обе стороны, приём
и отправка SMS, переход LTE → UMTS (3G) → LTE при звонке. Возврат LTE — примерно
через 1,5 секунды после события завершения вызова. Второй SIM для теста нет.
[Проверка связи и ограничения](validation/2026-12-08-cellular.md).

## Lights HAL из ALPS (опционально)

Исходник lights находится в `lights/` этого device-репозитория.
Перед lunch задать `export NIKEL_BUILD_LIGHTS_FROM_SOURCE=true`; общий флаг
`NIKEL_BUILD_ALPS_LIBRARIES=true` также выбирает этот HAL.
Сборка обеих архитектур: `make -j6 lights.mt6797 lights.mt6797_32`.
Стоковые блобы сохранены; при выборе исходников обе vendor-копии исключаются
из установки. Без этих флагов используется стоковый lights.
Модуль установлен на тестовый телефон: подтверждены ручная яркость экрана,
подсветка кнопок, зелёное, красное и оранжевое мигание уведомлений.
Красный включается после выключения остальных каналов; для оранжевого
используется стоковый селектор yellow и соответствующие права init/ueventd.
Синий пока не проверен.
[Аудит и результаты сборки](validation/2026-12-08-lights.md).

Индикация зарядки сохраняется при включённом экране. Уведомления получают
приоритет только при погашенном экране; пробуждение возвращает состояние LED батареи.

## Вибрация через HAL из ALPS

Nikel включает `TARGET_USES_VIBRATOR_HAL=true` и собирает `vibrator.mt6797`
для ARM32/ARM64. Применить `patches/frameworks-base-vibrator-hal.patch` в
frameworks/base: JNI VibratorService использует HAL через libhardware вместо
прямой записи legacy-кода. Для других плат сохранён прежний путь.
Резервный vibrator.default остаётся доступен загрузчику модулей.

Сборка: `make -j6 libandroid_servers libandroid_servers_32 vibrator.mt6797 vibrator.mt6797_32`.
HAL использует `/sys/class/timed_output/vibrator/enable`, без новых разрешений
sysfs или SELinux. После установки JNI нужна перезагрузка. Прежние JNI-библиотеки
и сведения о наличии HAL сохранены локально для отката.
[Аудит и проверка](validation/2026-12-08-vibrator.md).

На телефоне подтверждены импульс 300 мс и второй запрос 2000 мс с досрочной
отменой: оба ощущались, вибрация остановилась. Остаток времени драйвера сменился
с 1982 мс на 0 после отмены. Загрузка Android и открытие HAL подтверждены,
SELinux остаётся Enforcing. Тестовое приложение удалено, копии для отката
сохранены. Длительные виброшаблоны, звонки и уведомления отдельно не проверялись;
новый полный ZIP пока не собирался.

## Экспериментальный sensors HAL из ALPS

По умолчанию сохранён проверенный стоковый Bosch HAL для ARM64. Общий MTK HAL
из ALPS находится в `sensors/`, с локальными заголовками и конфигурацией платы.
Перед lunch включить `export NIKEL_BUILD_SENSORS_FROM_SOURCE=true`, затем
`make -j6 sensors.mt6797`. Общий флаг ALPS этот модуль автоматически не выбирает.
Только явный выбор заменяет lib64/hw в сборке; рабочий vendor-блоб и запись для
извлечения сохранены. Для сравнения использовать отдельный OUT_DIR либо удалять
сгенерированный sensors.mt6797.so при смене варианта, чтобы make не оставил
более свежий файл от другой сборки.

Объявлены акселерометр, гироскоп, магнитометр/ориентация, свет и приближение.
Совместимость с Bosch fusion, протокол событий, масштабирование, калибровка и
пробуждение ещё не проверены. Реализован и проверен нативный FIFO акселерометра BMI160: 1213 событий за 25 секунд,
48,713 Гц при запросе 50 Гц; обратных и будущих временных меток не обнаружено.
Свет и приближение подтверждены ранее. Общий нативный поток гироскопа BMI160
реагирует по трём осям одновременно с акселерометром: около 49 Гц при запросе
50 Гц, временные метки монотонны. Калибровка гироскопа, точная проверка знаков осей,
магнитометр и полное соответствие Bosch fusion ещё не завершены.
[Гироскоп: реализация, замеры и откат](validation/2026-12-08-bmi160-gyro.md). По выбору пользователя экспериментальный
HAL оставлен на тестовом телефоне; рабочий Bosch сохранён для отката.
Калибровки и заводские данные не менялись.
[Исследование протокола и проверка BMI160](validation/2026-12-08-bmi160-fifo.md).
[Аудит, откат и проверка сборки](validation/2026-12-08-sensors-alps.md).
