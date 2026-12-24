// Same index as 18.9. EN includes US. Use the compact HUD's glyph set.
#ifdef LAB
static unsigned testLocale77=3;
#endif
static unsigned locale77(void){
#ifdef LAB
 unsigned lang=testLocale77;
#else
 unsigned lang=*(volatile const BYTE*)(raceBase+0x1ff4);
 if(!lang)lang=*(volatile const BYTE*)(raceBase+0x1ff0);
#endif
 return lang<9?lang:0;
}
typedef struct {
 const wchar_t *passes,*clean,*loss,*seconds,*finish,*relay,*change;
} HudText77;
static const HudText77 *hud77(void){
 static const HudText77 rows[9]={
  {L"PASSES",L"CLEAN",L"YOU LOST",L"SECONDS",L"FINISH",L"RELAY",L"SWAP IN"},
  {L"UEBERHOLT",L"SAUBER",L"VERLOREN",L"SEKUNDEN",L"ZIEL",L"STAFFEL",L"WECHSEL IN"},
  {L"DEPASSES",L"PROPRES",L"PERDU",L"SECONDES",L"ARRIVEE",L"RELAIS",L"RELAIS DANS"},
  {L"SORPASSI",L"PULITI",L"HAI PERSO",L"SECONDI",L"TRAGUARDO",L"STAFFETTA",L"CAMBIO IN"},
  {L"ADELANTOS",L"LIMPIOS",L"HAS PERDIDO",L"SEGUNDOS",L"META",L"RELEVOS",L"CAMBIO EN"},
  {L"PASSAGENS",L"LIMPAS",L"PERDEU",L"SEGUNDOS",L"CHEGADA",L"REVEZAMENTO",L"TROCA EM"},
  {L"PŘEDJETÍ",L"ČISTĚ",L"PROHRA",L"SEKUND",L"CÍL",L"ŠTAFETA",L"ZMĚNA ZA"},
  {L"WYPRZEDZENIA",L"CZYSTE",L"PRZEGRANA",L"SEKUND",L"META",L"SZTAFETA",L"ZMIANA ZA"},
  {L"ОБГОНЫ",L"ЧИСТЫЕ",L"ПОРАЖЕНИЕ",L"СЕКУНД",L"ФИНИШ",L"ЭСТАФЕТА",L"СМЕНА ЧЕРЕЗ"}
 };
 return &rows[locale77()];
}
