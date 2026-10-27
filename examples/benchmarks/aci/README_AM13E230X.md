# ACI signal-chain benchmark

This example measures the execution time of a Field-Oriented Control (FOC)
signal chain on the device, using a simulated Asynchronous Current Induction
(ACI) motor model as the test load.

## Expected output

    ACI Benchmark - per-module averages (samples 500..599, 200 MHz clock):
      Step  0  ADC read          : <N> cycles
      Step  1  Clarke            : <N> cycles
      Step  2  Park              : <N> cycles
      Step  3  3x PID            : <N> cycles
      Step  4  Inverse Park      : <N> cycles
      [Step  5  ACI model (sim)] : <N> cycles
      Step  6  Flux estimator    : <N> cycles
      Step  7  Speed estimator   : <N> cycles
      Step  8  SVGEN             : <N> cycles
      Step  9  PWM write         : <N> cycles
      [Step 10  IClarke (sim)]   : <N> cycles
      ---------------------------------------------------
      Total real ISR (FOC only)  : <N> cycles
      Full signal chain          : <N> cycles

    Motor speed at end of test (expected ): <value>
    ACI benchmark PASS/FAIL

## Implementation notes

### TMU hardware acceleration

- <code>sinf</code>, <code>cosf</code>, <code>atan2f</code> are remapped to TMU CDE intrinsics (<code>sinf_tmu</code>,
  <code>cosf_tmu</code>, <code>atan2f_tmu</code>)
- The speed estimator (step 7) slip computation uses <code>divf_tmu</code> for the rotor
  flux division (<code>w_slip / psi_r_2</code>)

## External Connections

None — phase currents are fed back in software via the IClarke loopback.
