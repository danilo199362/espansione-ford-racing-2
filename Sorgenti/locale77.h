// Same index as 18.9. EN includes US. Use the compact HUD's glyph set.
#ifdef LAB
static unsigned testLocale77=3;
#endif
static unsigned locale77(void){
#ifdef LAB
 unsigned lang=testLocale77;
#else
 unsigned lang=*(volatile const BYTE*)(raceBase+0x1ff0);
#endif
 return lang<6?lang:0;
}
typedef struct {
 const wchar_t *passes,*clean,*loss,*seconds,*finish,*relay,*change;
} HudText77;
static const HudText77 *hud77(void){
 static const HudText77 rows[6]={
  {L"PASSES",L"CLEAN",L"YOU LOST",L"SECONDS",L"FINISH",L"RELAY",L"SWAP IN"},
  {L"UEBERHOLT",L"SAUBER",L"VERLOREN",L"SEKUNDEN",L"ZIEL",L"STAFFEL",L"WECHSEL IN"},
  {L"DEPASSES",L"PROPRES",L"PERDU",L"SECONDES",L"ARRIVEE",L"RELAIS",L"RELAIS DANS"},
  {L"SORPASSI",L"PULITI",L"HAI PERSO",L"SECONDI",L"TRAGUARDO",L"STAFFETTA",L"CAMBIO IN"},
  {L"ADELANTOS",L"LIMPIOS",L"HAS PERDIDO",L"SEGUNDOS",L"META",L"RELEVOS",L"CAMBIO EN"},
  {L"PASSAGENS",L"LIMPAS",L"PERDEU",L"SEGUNDOS",L"CHEGADA",L"REVEZAMENTO",L"TROCA EM"}
 };
 return &rows[locale77()];
}
