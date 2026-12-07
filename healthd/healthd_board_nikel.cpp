/*
 * Copyright (C) 2013 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <healthd.h>
#include <stdio.h>

static struct healthd_config* nikelConfig;

void healthd_board_init(struct healthd_config* config)
{
    nikelConfig = config;
}


int healthd_board_battery_update(struct android::BatteryProperties* props)
{
    // MT6797 exports millivolts; AOSP assumes microvolts and divides by 1000.
    // Read the original value to preserve precision. Leave standard uV kernels
    // on the normal BatteryMonitor conversion path.
    if (nikelConfig && !nikelConfig->batteryVoltagePath.isEmpty()) {
        FILE* input = fopen(nikelConfig->batteryVoltagePath.string(), "r");
        if (input) {
            int voltage = 0;
            if (fscanf(input, "%d", &voltage) == 1 && voltage >= 2000 && voltage <= 6000)
                props->batteryVoltage = voltage;
            fclose(input);
        }
    }
    // return 0 to log periodic polled battery status to kernel log
    return 1;
}

void healthd_board_mode_charger_draw_battery(struct android::BatteryProperties*)
{

}

void healthd_board_mode_charger_battery_update(struct android::BatteryProperties*)
{

}

void healthd_board_mode_charger_set_backlight(bool)
{

}

void healthd_board_mode_charger_init()
{

}
