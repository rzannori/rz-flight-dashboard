// Formato CSV del "GPS RZ" letto da RZ Flight Dashboard (1 riga per campione).
// Intestazione:  date,time_utc,lat,lon,fix,sats,hdop,alt_baro_m,alt_gps_m,temp_c,speed_kmh,course_deg
// - prima del fix lat/lon/alt_gps/speed/course restano VUOTI (l'app li ignora)
// - date può essere vuota o falsa finché il GPS non ha l'ora: l'app usa la prima data valida (>= 2020)
#pragma once
#include <stdio.h>
#include <math.h>

static const char RZ_CSV_HEADER[] = "date,time_utc,lat,lon,fix,sats,hdop,alt_baro_m,alt_gps_m,temp_c,speed_kmh,course_deg";

// Tutti i valori sono già "puliti": usa NAN dove il dato manca.
static inline int rzFormatLine(char *out, size_t n,
    int year, int month, int day, int hh, int mm, int ss,       // year<2020 => data vuota
    double lat, double lon, int fix, int sats, double hdop,
    double altBaro, double altGps, double tempC, double speedKmh, double courseDeg)
{
  char d[40], la[32], lo[32], hd[24], ag[24], sp[24], co[24], ab[24], tc[24];
  if (year >= 2020) snprintf(d, sizeof d, "%04d-%02d-%02d", year, month, day); else d[0] = 0;
  if (fix && !isnan(lat) && !isnan(lon)) { snprintf(la, sizeof la, "%.6f", lat); snprintf(lo, sizeof lo, "%.6f", lon); } else { la[0] = lo[0] = 0; }
  if (!isnan(hdop))  snprintf(hd, sizeof hd, "%.2f", hdop);  else hd[0] = 0;
  if (!isnan(altBaro)) snprintf(ab, sizeof ab, "%.1f", altBaro); else ab[0] = 0;
  if (fix && !isnan(altGps)) snprintf(ag, sizeof ag, "%.1f", altGps); else ag[0] = 0;
  if (!isnan(tempC)) snprintf(tc, sizeof tc, "%.1f", tempC); else tc[0] = 0;
  if (fix && !isnan(speedKmh))  snprintf(sp, sizeof sp, "%.1f", speedKmh);  else sp[0] = 0;
  if (fix && !isnan(courseDeg)) snprintf(co, sizeof co, "%.1f", courseDeg); else co[0] = 0;
  return snprintf(out, n, "%s,%02d:%02d:%02d,%s,%s,%d,%d,%s,%s,%s,%s,%s,%s",
                  d, hh, mm, ss, la, lo, fix ? 1 : 0, sats, hd, ab, ag, tc, sp, co);
}
