// x2 as a master for the A6 slave: mirror data, follow relay 1, count errors/UDP.
on('time', (hours, minutes) => {
  mbWrite(200, DEF_MB_U16, mbRead(110, DEF_MB_U16));
  mbWrite(201, DEF_MB_S16, mbRead(111, DEF_MB_S16));
  mbWrite(202, DEF_MB_U32, mbRead(112, DEF_MB_U32));
  mbWrite(204, DEF_MB_F32, mbRead(114, DEF_MB_F32));
  mbWrite(213, DEF_MB_U16, mbQuality(110));
  relay(1, mbRead(121, DEF_MB_U16) & 1);
});

on('btn_c', (gpio, value, count) => {
  if (gpio == 27) {
    mbWrite(130, DEF_MB_U16, 1);
  }
});

on('modbus_error', (address, error) => {
  mbWrite(220, DEF_MB_U16, mbRead(220, DEF_MB_U16) + 1);
});

on('udp', (peer, type, size) => {
  mbWrite(221, DEF_MB_U16, mbRead(221, DEF_MB_U16) + 1);
});
