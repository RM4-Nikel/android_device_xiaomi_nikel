# Xiaomi Redmi Note 4 (Nikel) — перенос LineageOS 16

Цель: Android 9, MT6797. Рабочая ветка порта — `lineage-16.0-test`.
Проверенная Android 6 остаётся в `cm-13.0`.

Порт пока не готов к сборке и не проверен на телефоне. Сохраняем нашу плату,
разделы, отдельный recovery, геометрию Boot, Tianma, Goodix, оси BMI160,
B6 tuning/метаданные/OTP, LED офлайн-зарядки и ИК. Конфигурацию SHIFT целиком
не наследуем.

Пути продукта и extraction helpers переведены на `vendor/lineage`.
Следующие задачи: Binder/hwbinder, sensors API 1.3 с batch/flush, службы HIDL,
графика и совместимость legacy blobs. Аудио, камера, RIL и SELinux требуют
адаптации под Pie. Патчи CM13 в `patches/` — справочник, не готовая очередь Pie.

Исходники HAL — `mtk/`, список blobs — `proprietary-blobs.txt`.
Ключи подписи в Git не включаются. Синхронизация не подтверждает работу железа.

[English](README.md)
