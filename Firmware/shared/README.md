# Shared firmware

Reserved for code reused by T1 and T2.

Planned modules:
- Morse character table, encoder and decoder
- Single-key timing and symbol parsing
- Shared message and packet definitions
- Delivery acknowledgements and link diagnostics

No shared transport or codec is implemented here yet. Keep display drivers and physical GPIO assignments in each terminal's own project.
