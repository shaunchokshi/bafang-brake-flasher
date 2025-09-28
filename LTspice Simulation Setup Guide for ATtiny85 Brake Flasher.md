# LTspice Simulation Setup Guide for ATtiny85 Brake Flasher

## Files Provided

I've created several LTspice files for your brake flasher circuit simulation:

### 1. **ATtiny85_Brake_Flasher_Simple.asc** (Recommended Starting Point)
- **Best for beginners**: Uses built-in IRFZ44N MOSFET model
- **Single behavioral source**: Models the entire ATtiny85 logic in one equation
- **Quick setup**: No external libraries required
- **Complete functionality**: Shows voltage sensing, threshold detection, and 2Hz flashing

### 2. **ATtiny85_Brake_Flasher_Complete.asc** (Advanced)
- **Detailed modeling**: Separate behavioral sources for each ATtiny85 function
- **More realistic**: Models ADC delays and separate logic blocks
- **Educational**: Shows how each part of the microcontroller works
- **Requires**: RFP30N06LE.lib file for accurate MOSFET modeling

### 3. **RFP30N06LE.lib** (MOSFET Model)
- **Accurate SPICE model** for the RFP30N06LE logic-level MOSFET
- **Includes**: Gate capacitances, body diode, thermal characteristics
- **Use with**: The complete simulation for maximum accuracy

### 4. **simulation_commands.txt** (Reference)
- **Simulation commands**: Copy-paste ready .tran commands
- **Plotting guide**: Which signals to plot and what to expect
- **Troubleshooting**: Solutions for common simulation issues
- **Measurements**: Automated parameter extraction commands

## Quick Start Instructions

### Step 1: Download and Install LTspice
1. Go to [Analog Devices LTspice page](https://www.analog.com/en/design-center/design-tools-and-calculators/ltspice-simulator.html)
2. Download LTspice XVII (latest version)
3. Install with default settings

### Step 2: Set Up the Simulation
1. **Create a new folder** on your computer (e.g., `C:\LTspice_Projects\Brake_Flasher\`)
2. **Copy all provided files** to this folder:
   - `ATtiny85_Brake_Flasher_Simple.asc`
   - `ATtiny85_Brake_Flasher_Complete.asc`
   - `RFP30N06LE.lib`
   - `simulation_commands.txt`

### Step 3: Open and Run the Simulation
1. **Launch LTspice**
2. **Open** `ATtiny85_Brake_Flasher_Simple.asc` (start with this one)
3. **Run simulation**: 
   - Click the "Run" button (or press F9)
   - In the dialog, enter: **Start time: 0**, **Stop time: 8**
   - Click "OK"

### Step 4: View Results
1. **Add traces** by clicking on the signal names or wires in the schematic
2. **Essential plots to add**:
   - `V(VIN)` - Input voltage (38V/57V switching)
   - `V(SENSE)` - Voltage divider output
   - `V(GATE_DRIVE)` - MOSFET gate signal
   - `I(R_LAMP)` - Lamp current (shows flashing)

## Expected Simulation Results

### Time 0-1 seconds: Running Mode
- **VIN**: 38V (steady)
- **SENSE**: 2.92V (below threshold)
- **GATE_DRIVE**: 5V (constant - MOSFET ON)
- **Lamp Current**: ~2.5A (steady)

### Time 1-3 seconds: Brake Mode
- **VIN**: 57V (steady)
- **SENSE**: 4.38V (above threshold)
- **GATE_DRIVE**: 0V/5V alternating every 250ms
- **Lamp Current**: 0A/2.5A pulsing at 2Hz

### Time 3-5 seconds: Running Mode (repeat)
### Time 5-7 seconds: Brake Mode (repeat)

## Circuit Analysis Features

### Voltage Sensing Circuit
- **R1 (120kΩ) and R2 (10kΩ)** create voltage divider
- **Scaling factor**: 10k/(120k+10k) = 0.077
- **38V input** → 2.92V sense voltage
- **57V input** → 4.38V sense voltage

### Threshold Detection
- **Threshold**: 3.66V sense voltage
- **Equivalent input**: ~47V (midway between 38V and 57V)
- **Hysteresis**: Can be added for noise immunity

### Flash Generation
- **Frequency**: 2Hz (500ms period)
- **Duty cycle**: 50% (250ms on, 250ms off)
- **Logic**: `if((time-int(time/0.5)*0.5)<0.25, 0, 5)`

### MOSFET Switching
- **Logic-level drive**: 5V gate voltage fully turns on MOSFET
- **Low Rds(on)**: Minimal voltage drop and power dissipation
- **Fast switching**: Clean on/off transitions

## Advanced Analysis Options

### Parametric Sweeps
Add these commands to explore design variations:

```spice
.step param THRESHOLD 3.0 4.0 0.2
.param THRESHOLD=3.66
```

### Temperature Analysis
```spice
.temp -40 85
.step temp list -40 25 85
```

### Monte Carlo Analysis
```spice
.step param TOLERANCE 0.95 1.05 0.01
```

### Power Analysis
Add these measurements:
```spice
.meas tran avg_power AVG V(LAMP_PLUS)*I(R_LAMP)
.meas tran rms_current RMS I(R_LAMP)
```

## Troubleshooting Common Issues

### Simulation Won't Start
- **Check file paths**: Ensure all files are in the same directory
- **Verify syntax**: Look for typos in component values
- **Reduce complexity**: Start with the simple version first

### Convergence Problems
Add these options to the schematic:
```spice
.options gmin=1e-12
.options abstol=1e-12
.options reltol=1e-3
```

### MOSFET Model Not Found
- **Use built-in model**: Change `RFP30N06LE` to `IRFZ44N` temporarily
- **Check library path**: Ensure `RFP30N06LE.lib` is in the same folder
- **Add include statement**: `.include RFP30N06LE.lib`

### Slow Simulation
- **Reduce timespan**: Use `.tran 0 4` instead of `.tran 0 8`
- **Increase timestep**: Use `.tran 0 8 0 10m` for faster simulation
- **Simplify circuit**: Remove unnecessary components

## Next Steps

1. **Start with the simple version** to understand basic behavior
2. **Experiment with parameters** like threshold voltage and flash rate
3. **Move to the complete version** for detailed analysis
4. **Add your own modifications** like different flash patterns
5. **Export results** for documentation and design verification

## Real-World Validation

After simulation, compare results with your physical prototype:
- **Threshold voltage**: Measure actual ADC readings at 38V and 57V
- **Flash timing**: Verify 2Hz rate with oscilloscope
- **Power consumption**: Compare simulated vs. measured lamp current
- **Temperature effects**: Test circuit at different temperatures

This simulation will give you confidence in your design before building the final PCB!
