#ifndef STRUCT_PIPBOYCONF
#define STRUCT_PIPBOYCONF
#pragma once
#include <string>

typedef struct pipboyconfig
{
  //================System======================
  bool debug = false;
  bool demo_mode = false;
  //================STAT========================
  std::string player_name = "Goldstein";
  std::string player_level = "30";
  int player_exp = 70;
  std::string player_hp = "212";
  std::string player_hp_max = "212";
  std::string player_ap = "70";
  //================INV=========================
  //================DATA========================
  std::string QRcode_URL = "https://instagram.com/sam_shute";
  //================MAP=========================
  //================RADIO=======================
  

} PIPBOYCONFIG;


#endif