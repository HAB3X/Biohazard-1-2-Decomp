/* FILE 2 ONLY | game > enemies > crowd > crowd_layout_f2.c */
/* Where the crowds stand, File 2. The same places as File 1's table (crowd_layout_f1.c); File 2 has no table of
   low-detail zombie places.

   Games: File 2 only.
   Versions: Japanese. */
#include "crowd_place.h"
#include "low_detail_zombie.h"

/* The figures' places: three crowds of four. For each figure: where it stands, the size of its sway and the frames one
   sway takes (0: it stands still). */
CrowdPlace D_00725C00[3][4] = {
    {
        { { 13852.0f, 300.0f, 7965.0f }, 5, 96 },
        { { 13822.0f, 300.0f, 5735.0f }, 5, 80 },
        { { 14072.0f, 300.0f, 6865.0f }, 5, 64 },
        { { 13982.0f, 300.0f, 8355.0f }, 5, 48 },
    },
    {
        { { 13992.0f, 300.0f, 6765.0f }, 5, 96 },
        { { 14172.0f, 300.0f, 5595.0f }, 5, 80 },
        { { 14022.0f, 300.0f, 6065.0f }, 5, 64 },
        { { 13892.0f, 300.0f, 5675.0f }, 5, 48 },
    },
    {
        { { 13932.0f, 300.0f, 5925.0f }, 5, 0 },
        { { 14532.0f, 300.0f, 5565.0f }, 5, 0 },
        { { 13752.0f, 300.0f, 5995.0f }, 5, 0 },
        { { 14032.0f, 300.0f, 6035.0f }, 5, 0 },
    },
};

/* The movement of the low-detail zombie's six body parts, as in File 1's table. */
NodeCurves D_006E4930[6] = {
    { NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL },
    {
        (CurveKey *)D_00725CC0, (CurveKey *)D_00725D50, (CurveKey *)D_00725DD0,
        (CurveKey *)D_00725E50, (CurveKey *)D_00725ED0, (CurveKey *)D_00725F50,
    },
    { (CurveKey *)D_00725FD0, (CurveKey *)D_00726060, (CurveKey *)D_007260E0, NULL, NULL, NULL },
    { (CurveKey *)D_00726160, (CurveKey *)D_007261F0, (CurveKey *)D_00726270, NULL, NULL, NULL },
    { (CurveKey *)D_007262F0, (CurveKey *)D_00726380, (CurveKey *)D_00726400, NULL, NULL, NULL },
};
