# Must Do

- [x] fix the issue of unused pins having a considerably wasteful output voltage (likely GPIO2, GPIO7, GPIO6)
- [ ] test I2C clock and SCL timing config if they are valid (Logic Analyzer or Oscilloscope needed)
- [ ] Implement `cleanup` gotos in functions that can use them (especially in the I2C Driver)
- [ ] Create test cases for I2C data transmission (I2C writing)

# Future

- [ ] Peripheral Recovery Feature: resets the I2C controller's FSM and restore to an idle state when timeout
