#ifndef STRUCT_PIPBOYCONF
#define STRUCT_PIPBOYCONF

typedef struct pipboyconfig
{
  //================System======================
  bool debug;
  bool demo_mode;
  //================STAT========================
  const char *player_name;
  const char *player_level;
  int player_exp;
  const char *player_hp;
  const char *player_hp_max;
  const char *player_ap;
  //================INV=========================
  //================DATA========================
  const char *QRcode_URL;
  //================MAP=========================
  //================RADIO=======================
  

} PIPBOYCONFIG;


#endif