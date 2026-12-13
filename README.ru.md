# Xiaomi Redmi Note 4 (Nikel) — перенос LineageOS 16

Цель: Android 9, MT6797. Рабочая ветка порта — `lineage-16.0-test`.
Проверенная Android 6 остаётся в `cm-13.0`.

Pie загружается до рабочего стола. Проверены графика с HWC и включение Bluetooth;
остальное оборудование проходит перенос. SELinux пока permissive для bring-up.
Актуальное состояние — в [матрице оборудования](docs/los16-bringup-matrix-20261213.md).
Исходный ZIP ещё не содержит последующих исправлений на телефоне; новый полный
ZIP пока не пересобран. Сохраняем нашу плату,
разделы, отдельный recovery, геометрию Boot, Tianma, Goodix, оси BMI160,
B6 tuning/метаданные/OTP, LED офлайн-зарядки и ИК. Конфигурацию SHIFT целиком
не наследуем.

Binder/hwbinder/vndbinder собраны в тестовом ядре; проверки структуры UAPI
для ARM32/ARM64 прошли. Упаковка Pie выбирает исходные HAL вместо одноимённых
блобов. Подключены начальные HIDL-адаптеры графики, аудио, lights, vibrator,
power, ИК, GNSS и хранения учётных данных. Это не подтверждает их работу
со стоковыми модулями на телефоне. GPS и power компилируются с заголовками Pie.
Policy, neverallow и проверки атрибутов file contexts проходят. Отдельные домены железа в policy не помечались permissive; штатные отладочные
домены Lineage userdebug сохранены.

Сборка из корня Android с Java 8 и Python 2.7:

```sh
LINEAGE_BUILD=nikel device/xiaomi/nikel/tools/build-los16-test.sh -j4
```

Сначала применить платформенные патчи из `patches/los16/` по инструкции там.
Sensors API 1.3 с batch/flush, мосты камеры/RIL и остальные проверки ABI и
работы оборудования ещё впереди. Патчи CM13 в остальных каталогах `patches/`
остаются справочником, а не готовой очередью для Pie.

Исходники HAL — `mtk/`, список blobs — `proprietary-blobs.txt`.
Ключи подписи в Git не включаются. Синхронизация не подтверждает работу железа.

[English](README.md)

В тестовых `userdebug`/`eng` Boot временно задан глобальный permissive через
`androidboot.selinux=permissive` для сбора AVC на железе. Компиляция policy и
neverallow остаются включены. Для `user` этот параметр не добавляется.
Фактический режим ещё нужно проверить после загрузки.

[Initial full build and open gates](docs/los16-build-20261213.md).

Wi-Fi bring-up and runtime validation: [2026-12-13 report](docs/los16-wifi-bringup-20261213.md).

Платформенная очередь сокращена до семи итоговых патчей; выбор HAL и Bluetooth transport перенесены в device. См. [аудит](docs/los16-platform-patch-cleanup-20261213.md).

Вариант после переноса патчей установлен без очистки данных: [проверка на телефоне](docs/los16-platform-cleanup-phone-test-20261213.md). Подтверждены переподключение Wi-Fi, подключение Bluetooth-периферии и плавная графика без артефактов. Звук мультимедиа и звонков через Bluetooth в этой установке ещё не проверен.
