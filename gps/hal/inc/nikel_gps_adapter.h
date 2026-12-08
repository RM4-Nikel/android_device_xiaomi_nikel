#pragma once
#include <hardware/gps.h>
#include "hal_mnl_interface_common.h"
/* Convert legacy Nikel PRNs; do not cast newer Android GNSS callback structs. */
bool nikel_convert_sv(const gnss_sv_info *wire, GpsSvStatus *out);
