# Offline charging validation — 2026-12-08

The phone previously remained on the Mi logo when a cable was connected while
powered off. The device lacked the stock KPOC/fuel-gauge startup chain.

Added stock kpoc_charger, fuelgauged and libshowlogo.so, a charger-only init
trigger that mounts System read-only, and a raw /logo fstab entry used for
read-only logo access. The executable entrypoints live in the Boot ramdisk
with explicit, separate enforcing SELinux domains. No new permissive domain,
charging thresholds, kernel changes or factory partition writes were added.

Validation:
- bootimage build and verify-boot.py passed; stock kernel retained.
- Boot size: 9,848,832 bytes; SHA256:
  bbbb9a1b8ad395c75d658688e669ef183168413e0af7f6a6abd79d7e41f4a175
- Installed through TWRP; Boot readback matched exactly. Previous Boot saved
  privately. Three System components were also compared byte-for-byte.
- User confirmed battery display after power-off and charger connection.
- User subsequently confirmed normal Android startup and charging work.

This validates the tested phone and visual/startup behavior. Charge-rate,
thermal, low-battery and long-duration tests were not performed. No updated
full ZIP has been produced for this change. User data was preserved.

Stock component SHA256:

```text
4dbe0fb1b46040c7f77685bcd3ded3ade667e6dfcccc38eae3f51809f33e843e  bin/kpoc_charger
60c7ab9562cd7845e9c7fe0a51c2854ac21d3eb6910a23a36b86f4983f774cdf  bin/fuelgauged
9db49f275fb685d3400731c82d2ccd6dafffde7798ae1d8e7c5e97572e7c8eef  lib/libshowlogo.so
```

Русский: офлайн-зарядка показывает батарею; пользователь подтвердил обычную
загрузку Android и зарядку после проверки. Данные не очищались. Полный ZIP
с этим исправлением пока не собирался.
