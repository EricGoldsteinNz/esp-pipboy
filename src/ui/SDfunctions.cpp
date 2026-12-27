#include "SDfunctions.h"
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

static const char *TAG = "SD_JSON";


static const char *cJSONRetrieveString(cJSON *root, const char *name, const char *defaultvalue){
    cJSON *value = cJSON_GetObjectItemCaseSensitive(root, name);
    if (value != NULL && cJSON_IsString(value) && (value->valuestring != NULL)) {
        ESP_LOGI(TAG, "%s: %s", name, value->valuestring);
        return value->valuestring;
    }else{
        ESP_LOGI(TAG, "%s: %s (DEFAULT)", name, defaultvalue);
        return defaultvalue;
    } 
}

static bool cJSONRetrieveBool(cJSON *root, const char *name, bool defaultvalue){
    cJSON *value = cJSON_GetObjectItemCaseSensitive(root, name);
    if (value != NULL && cJSON_IsBool(value)){
        ESP_LOGI(TAG, "%s: %d", name, cJSON_IsTrue(value));
        if (cJSON_IsTrue(value))return true;
        else return false;
        
    }
    else{
        ESP_LOGI(TAG, "%s: %d (DEFAULT)", name, defaultvalue);
        return defaultvalue;
    } 
}

void readConfigFromSD(const char * filepath, PIPBOYCONFIG *pipboyconf) {
    //TODO Check the file exists, if not create a new copy and return.

    // Open the file in binary read mode
    FILE *f = fopen(filepath, "rb");
    if (f == NULL) {
        ESP_LOGE(TAG, "Failed to open file: %s", filepath);
        return;
    }

    // 2. Determine file size
    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (file_size <= 0) {
        ESP_LOGE(TAG, "File is empty or invalid");
        fclose(f);
        return;
    }

    // Allocate memory (+1 for null terminator) and read contents
    char *json_buffer = (char *)malloc(file_size + 1);
    if (json_buffer == NULL) {
        ESP_LOGE(TAG, "Failed to allocate memory for JSON");
        fclose(f);
        return;
    }

    size_t bytes_read = fread(json_buffer, 1, file_size, f);
    json_buffer[bytes_read] = '\0'; // Null-terminate the string
    fclose(f);

    // 4. Parse the JSON string
    cJSON *root = cJSON_Parse(json_buffer);
    free(json_buffer); // Free the raw string buffer once parsed

    if (root == NULL) {
        const char *error_ptr = cJSON_GetErrorPtr();
        ESP_LOGE(TAG, "JSON Parse Error before: %s", error_ptr ? error_ptr : "unknown");
        return;
    }

    // Extract values
	//================System======================
    pipboyconf->debug = cJSONRetrieveBool(root,"debug", false);
    pipboyconf->demo_mode = cJSONRetrieveBool(root,"demo_mode", false);
    //================STAT========================
	pipboyconf->player_name = cJSONRetrieveString(root,"player_name", "Goldstein");
	pipboyconf->player_level = cJSONRetrieveString(root,"player_level", "30");
	pipboyconf->player_exp = atoi(cJSONRetrieveString(root,"player_exp", "70"));
	pipboyconf->player_hp = cJSONRetrieveString(root,"player_hp", "212");
	pipboyconf->player_hp_max = cJSONRetrieveString(root,"player_hp_max", "212");
	pipboyconf->player_ap = cJSONRetrieveString(root,"player_ap", "70");
    //================DATA========================
    pipboyconf->QRcode_URL = cJSONRetrieveString(root,"QRcode_URL", "");

    // Delete the cJSON object to prevent memory leaks
    cJSON_Delete(root);
}


//TODO Create config file if not found?
//TODO Write config file for changes on the fly?