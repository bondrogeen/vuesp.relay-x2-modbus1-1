// Slave scenario: publish live data into the bank and accept relay commands.
// Bank layout (shared with the master profile):
//   140 U16 counter, 141 S16 negative, 142 U32 (2 regs), 144 F32 (2 regs),
//   150 U16 inputs, 151 U16 relay states, 160/161 writable commands.
mbWritable(160, 4);

$u0 = 0;

on('time', (hours, minutes) => {
  $u0 = $u0 + 1;
  mbWrite(140, DEF_MB_U16, $u0);
  mbWrite(141, DEF_MB_S16, 0 - $u0);
  mbWrite(142, DEF_MB_U32, $u0 * 1000);
  mbWrite(144, DEF_MB_F32, $u0);
  mbWrite(150, DEF_MB_U16, (input(1) ? 1 : 0) + (input(2) ? 2 : 0));
  mbWrite(151, DEF_MB_U16, (relay(1) ? 1 : 0) + (relay(2) ? 2 : 0));
});

on('modbus_write', (address, count, fc) => {
  if (address == 160) {
    relay(1, mbRead(160, DEF_MB_U16) ? 1 : 0);
  }
  if (address == 161) {
    relay(2, mbRead(161, DEF_MB_U16) ? 1 : 0);
  }
});
