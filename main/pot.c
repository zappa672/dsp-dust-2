#include "pot.h"

#include <math.h>
#include <unistd.h>

#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"


static const char *TAG = "dsp-dust-2-pot";


#define POT_ADC_ATTEN                ADC_ATTEN_DB_11
#define POT_ADC_UNIT                 ADC_UNIT_2
#define POT_GAIN_ADC_CHANNEL         ADC_CHANNEL_7 // GPIO 26
#define POT_BRIGHT_ADC_CHANNEL       ADC_CHANNEL_9 // GPIO 27
#define POT_ADC_BITWIDTH             SOC_ADC_DIGI_MAX_BITWIDTH

static const double max_raw = pow(2, POT_ADC_BITWIDTH) - 1.0;

static adc_cali_handle_t pot_adc_cali_handle;
static adc_oneshot_unit_handle_t pot_adc_handle;

void pot_configure(void) {
    ESP_LOGI(TAG, "calibration scheme version is %s", "Line Fitting");

    adc_cali_line_fitting_config_t cali_config = {
        .unit_id = POT_ADC_UNIT,
        .atten = POT_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_cali_create_scheme_line_fitting(&cali_config, &pot_adc_cali_handle));

    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = POT_ADC_UNIT,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &pot_adc_handle));

    adc_oneshot_chan_cfg_t oneshot_chan_config = {
        .bitwidth = POT_ADC_BITWIDTH,
        .atten = POT_ADC_ATTEN,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(pot_adc_handle, POT_GAIN_ADC_CHANNEL, &oneshot_chan_config));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(pot_adc_handle, POT_BRIGHT_ADC_CHANNEL, &oneshot_chan_config));
}

double pot_bright(void) {
  int bright_raw;
  ESP_ERROR_CHECK(adc_oneshot_read(pot_adc_handle, POT_BRIGHT_ADC_CHANNEL, &bright_raw));
  return bright_raw / max_raw;
}

double pot_gain(void) {
  int gain_raw;
  ESP_ERROR_CHECK(adc_oneshot_read(pot_adc_handle, POT_GAIN_ADC_CHANNEL, &gain_raw));
  return gain_raw / max_raw;
}
