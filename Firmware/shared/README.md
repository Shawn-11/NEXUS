# Shared firmware

NexusComms • Morse encoder and decoder, single-key timing, text input, message composer, inbox, packet protocol and ESP-NOW delivery acknowledgements.

Both PlatformIO projects use the same library through a relative symlink dependency. Display and GPIO drivers remain terminal-specific.

The protocol broadcasts short, unencrypted messages of up to 128 supported text characters on the current ESP32 radio channel. Receivers keep the latest eight messages in RAM and acknowledge valid packets. Retransmissions retain their message identifier to suppress duplicate entries while they remain in the inbox.

Host protocol test (optional):
```sh
c++ -std=c++11 Firmware/shared/tests/protocol_test.cpp -o /tmp/nexus-protocol
/tmp/nexus-protocol
```
