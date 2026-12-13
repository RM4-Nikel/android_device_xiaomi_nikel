# Nikel legacy fingerprint HIDL bridge

Based on stock Pie hardware/interfaces/biometrics/fingerprint/2.1/default, Apache-2.0. Device-local changes select the actual Goodix node/module, preserve both modern 2.1 and legacy 2.0 device ABIs, and translate real synchronous legacy enumeration into HIDL callbacks. Legacy removal callback counts are tracked from real enumeration, not read from the old shorter message field. Hardware authentication tokens, enrollment challenges and authenticator IDs pass through unchanged. No success token or fingerprint is fabricated.

Goodix gf_fingerprint HMI id was checked in the stock ELF relocation data. Older stock Android Binder fingerprintd is disabled for Pie; its Goodix companion daemon remains. Compilation and real HAL startup are separate gates from enrollment, wrong-finger rejection and secure unlock validation.
