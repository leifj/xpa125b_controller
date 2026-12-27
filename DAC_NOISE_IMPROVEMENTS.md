# XPA125B Controller DAC Noise Reduction Improvements

## Problem Analysis
The XPA125B controller's DAC output was exhibiting high noise levels due to several software-related issues:

1. **No DAC Filtering**: Direct, instantaneous voltage changes without smoothing
2. **Unfiltered ADC Input**: Raw analogRead values for Yaesu band voltage without noise filtering
3. **Timing Issues**: DAC updates occurring simultaneously with high-frequency WiFi/MQTT operations
4. **No Update Rate Limiting**: DAC being updated as fast as the main loop runs
5. **Electrical Noise**: WiFi transmissions causing electrical interference on DAC output

## Software Improvements Implemented

### 1. DAC Output Filtering and Smoothing
- **Added low-pass filtering** to DAC voltage transitions using exponential smoothing
- **Rate limiting** DAC updates to 10ms intervals to prevent excessive switching
- **Hysteresis** to only update DAC when voltage change > 1mV

```cpp
// Filtered DAC output function
void updateDacVoltage(float target_voltage) {
  target_dac_voltage = target_voltage;
  unsigned long now = millis();
  if (now - last_dac_update >= DAC_UPDATE_INTERVAL) {
    current_dac_voltage = (DAC_FILTER_ALPHA * target_dac_voltage) +
                         ((1.0f - DAC_FILTER_ALPHA) * current_dac_voltage);
    if (abs(current_dac_voltage - bandVoltageDac.outputVoltage()) > 0.001f) {
      bandVoltageDac.outputVoltage(current_dac_voltage);
    }
    last_dac_update = now;
  }
}
```

### 2. ADC Input Filtering
- **Added low-pass filtering** to Yaesu band voltage ADC readings
- **Slower filter coefficient** (0.05) for stable ADC readings

```cpp
// Apply low-pass filter to ADC reading
filtered_yaesu_voltage = (ADC_FILTER_ALPHA * raw_voltage) +
                        ((1.0f - ADC_FILTER_ALPHA) * filtered_yaesu_voltage);
```

### 3. WiFi Noise Reduction
- **Added configurable delay** after WiFi operations to allow electrical noise to settle
- **Default 50ms delay** after MQTT/WiFi operations before continuing

### 4. Configuration Management
- **Added `/dacconfig` endpoint** for runtime configuration of noise reduction settings
- **Configurable parameters**:
  - `dac_noise_reduction`: Enable/disable noise reduction features
  - `wifi_noise_delay`: Delay in ms after WiFi operations

## Usage

### Web Interface
Access `http://xpa125b.local/dacconfig` to view current settings:
```json
{
  "dac_noise_reduction": true,
  "wifi_noise_delay": 50
}
```

### Configuration via API
```bash
# Enable noise reduction with 100ms WiFi delay
curl "http://xpa125b.local/dacconfig?noise_reduction=true&wifi_delay=100"

# Disable noise reduction
curl "http://xpa125b.local/dacconfig?noise_reduction=false"
```

## Expected Improvements

1. **Reduced DAC Output Noise**: Low-pass filtering eliminates high-frequency noise
2. **Smoother Band Transitions**: Gradual voltage changes prevent amplifier stress
3. **Stable ADC Readings**: Filtered input prevents erratic band switching
4. **Less Electrical Interference**: WiFi operation delays reduce electrical noise coupling
5. **Configurable Behavior**: Runtime adjustment of noise reduction parameters

## Hardware Considerations

While these software improvements significantly reduce noise, consider these additional hardware measures:

1. **DAC Output Filtering**: Add RC low-pass filter (10kΩ + 0.1µF) on DAC output
2. **Power Supply Decoupling**: Additional 10µF capacitor near ESP32 power pins
3. **Ground Plane**: Ensure proper grounding between ESP32 and amplifier
4. **Shielding**: Shield DAC output cable if long runs are required

## Testing

Monitor DAC output voltage stability using:
- Oscilloscope on GPIO25/DAC output
- Multimeter measuring amplifier band voltage input
- Serial output showing filtered vs raw ADC values

The improvements should result in much cleaner, more stable DAC output with significantly reduced noise.