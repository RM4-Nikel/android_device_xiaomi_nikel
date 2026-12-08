/* Nikel CM13 callback adapter for the stock MTK GPS wire ABI. */
#include "nikel_gps_adapter.h"
#include <string.h>
#include <math.h>

bool nikel_convert_sv(const gnss_sv_info *wire, GpsSvStatus *out) {
    if (!wire || !out || wire->num_svs<0 || wire->num_svs>GNSS_MAX_SVS) return false;
    memset(out,0,sizeof(*out));out->size=sizeof(*out);
    bool seen[256]={false};
    /* The CM13 masks describe GPS PRNs only. Keep those entries before other
     * constellations when the 256-entry wire list exceeds GPS_MAX_SVS. */
    for (int pass=0;pass<2;pass++) for (int i=0;i<wire->num_svs;i++) {
        const gnss_sv *s=&wire->sv_list[i];int prn=s->prn;
        bool gps=prn>=1 && prn<=32;
        if ((pass==0)!=gps || prn<1 || prn>255 || seen[prn]) continue;
        if (!isfinite(s->snr) || s->snr<0 || !isfinite(s->elevation) ||
            s->elevation < -90 || s->elevation>90 || !isfinite(s->azimuth) ||
            s->azimuth<0 || s->azimuth>360) continue;
        seen[prn]=true;
        if (gps) {
            uint32_t bit=UINT32_C(1)<<(prn-1);
            if(s->has_ephemeris)out->ephemeris_mask|=bit;
            if(s->has_almanac)out->almanac_mask|=bit;
            if(s->used_in_fix)out->used_in_fix_mask|=bit;
        }
        if (out->num_svs>=GPS_MAX_SVS) continue;
        GpsSvInfo *d=&out->sv_list[out->num_svs++];
        d->size=sizeof(*d);d->prn=prn;d->snr=s->snr;
        d->elevation=s->elevation;d->azimuth=s->azimuth;
    }
    return true;
}
