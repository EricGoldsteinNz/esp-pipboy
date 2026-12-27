
#pragma once

#include <stdio.h>
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/sdspi_host.h"
#include "driver/spi_common.h"
#include <stdio.h>
#include <stdlib.h>
#include "esp_log.h"
#include "cJSON.h"
#include "pipboyconfig.h"

void readConfigFromSD(const char * filepath, PIPBOYCONFIG *pipboyconf);

static const char *cJSONRetrieveString(cJSON *root, const char *name, const char *defaultvalue);

static bool cJSONRetrieveBool(cJSON *root, const char *name, bool defaultvalue);

//TODO Create config file if not found?
//TODO Write config file for changes on the fly?