* Include ONCE in the existing Q3 oscillator simulation.
* Existing Q3 -> C67(100pF) -> R34(0ohm) -> LO_OUT must remain.
* Do NOT include the test sine source or 50ohm source resistor.
.include ETC1-1-13TR.lib
XT2_LOAD T2_PIN1 T2_PIN2 0 T2_NC4 LO_OUT 0 ETC1_1_13TR
C74_LOAD T2_PIN1 LOIP 10n
C75_LOAD T2_PIN2 LOIM 10n
VLO_BIAS LO_BIAS 0 0.36
RLO_P LOIP LO_BIAS 25
RLO_M LOIM LO_BIAS 25
