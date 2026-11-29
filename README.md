# can-decoder
Status: in progress, milestone 2 of 7, run ICSim and watch traffic

Learning project inspired by linux-can can-utils. A hand-written C tool. Milestone 1 done: reads raw CAN frames and prints ID, length, and data in hex. Signal decoding not yet implemented.

## Requirements
Linux, SocketCAN, gcc, make, can-utils (for testing)

## Building
vcan0 setup
```
sudo modprobe vcan
sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0
ip link show vcan0        # check: should say UP
```

Build
```
make                      # builds build/can-decoder
```

## Usage
Run the decoder, then send a frame from a second terminal:
```
./build/can-decoder
cansend vcan0 123#DEADBEEF
```

Output:
```
socket fd: 3
interface index: 5
SFF_CAN message ID: 123, frame len: 4
can frame data:
DE AD BE EF
```

## License
This project is licensed under the terms of the GPL-3.0-or-later license. See `LICENSE`.
