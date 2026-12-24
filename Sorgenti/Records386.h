// Stable x86 interface shared by the expansion and both Collection plugins.
// 323 supplies optional names parallel to 316. 322 snapshots the solo result
// before HIGH.UI initialisation, which unloads the race.
typedef struct { DWORD points; wchar_t car[40]; } Entry386;
typedef struct { Entry386 rows[5]; int highlight; } Cars386;
typedef struct { Cars386 list; int retired; } Records386;
