* AD8343 RF input + actual MIXER_IF input network, connected to RF_OUT.
* Created 2026-10-17. UNOFFICIAL linear small-signal LOAD ONLY.
* Use once: .include "AD8343_RF_Load_RF_OUT.inc"
* This file is self-contained; no separate transformer .lib is required.
* No .end, analysis commands, independent sources, or extra 50-ohm load.
* R_DC_RETURN=1G is a numerical DC reference across the input only.
* It prevents a floating node between amplifier and mixer coupling caps;
* its loading error in the intended band is below 0.00001 percent.
*
* CONNECTION: RF_OUT is the RF amplifier output AFTER C65=1n and R29=22.
* This matches the existing RF_FrontEnd_Simulation RF_OUT net label.
* Include this file once; keep the existing RF_OUT label.
* Do not also place the represented T1/input network or a dummy load there.
* Existing amplifier C65/R29 must remain; they are NOT duplicated here.
*
* Verified against local FM_Radio/MIXER_IF.kicad_sch and Oct-14 schematic:
* C79=C80=10n; T1 pin order = 1,2,3,4(NC),5,reference.
* RF -> C79 -> T1.1; REF -> C80 -> T1.2;
* T1.5 -> Z2A1=18n -> MATCH_P; T1.3 -> Z2B1=18n -> MATCH_M.
* Z1=47p bridges MATCH_P/MATCH_M, BEFORE R18/R19=5.1 each.
* INPP/INPM -> L12/L13=56n -> R39/R40=68.1 -> REF.
*
* AD8343 Rev.B Table 1 p3: differential Z at 50MHz = 5.6+j1.4 ohm,
* bias resistors 68.1 ohm, VPOS=5V, nominal 25C, normal operation.
* Narrowband RL approximation: Rdiff=5.6, Ldiff=1.4/(2*pi*50e6).
* Equal halves reproduce differential Z; common-mode Z is ASSUMED,
* not characterized. External bias networks are represented separately.
* p18 also gives a rough low-frequency estimate of 5 ohm + 3nH.
* Optional sensitivity check: change the two parameters to 5 and 3n.
* Neither approximation is a measured 88-108MHz fit or a tolerance bound.
* Source: https://www.analog.com/media/en/technical-documentation/data-sheets/AD8343.pdf
*
* Intended use: nominal 88-108MHz RF amplifier AC loading / small-signal
* transient loading. Original T1 fit spans 4.5-588.6225MHz, but was supplied
* for LO use. Its RF-band error has NOT been independently revalidated.
* AC ground substitutes for internal bias rails; 1.2V input DC and supply
* current are NOT reproduced. Do not use this model for DC mixer bias,
* mixing/IF output, noise figure, compression, IIP3, LO leakage, startup,
* common-mode stability, or large-signal/harmonic accuracy.
* PCB parasitics and discrete L/C ESR/SRF are not characterized here.
*
.param AD43RF_RDIFF=5.6
.param AD43RF_LDIFF=4.456338407n
XAD43RF_LOAD RF_OUT 0 AD43RF_FRONTEND RDIFF={AD43RF_RDIFF} LDIFF={AD43RF_LDIFF}

.subckt AD43RF_FRONTEND RF REF params: RDIFF=5.6 LDIFF=4.456338407n
R_DC_RETURN RF REF 1G
C_C79 RF T1_P1 10n
C_C80 REF T1_P2 10n
X_T1 T1_P1 T1_P2 T1_P3 T1_NC4 T1_P5 REF AD43RF_ETC1_1_13TR
L_Z2A1 T1_P5 MATCH_P 18n Rser=0
L_Z2B1 T1_P3 MATCH_M 18n Rser=0
C_Z1 MATCH_P MATCH_M 47p
R_R18 MATCH_P INPP 5.1
R_R19 MATCH_M INPM 5.1
L_L12 INPP BIAS_P 56n Rser=0
R_R39 BIAS_P REF 68.1
L_L13 INPM BIAS_M 56n Rser=0
R_R40 BIAS_M REF 68.1
* Symmetric half-circuit: total differential R and L, NOT per-leg values.
L_CORE_P INPP CORE_P {LDIFF/2} Rser=0
R_CORE_P CORE_P REF {RDIFF/2}
L_CORE_M INPM CORE_M {LDIFF/2} Rser=0
R_CORE_M CORE_M REF {RDIFF/2}
.ends AD43RF_FRONTEND

* Embedded user-supplied transformer. ONLY subcircuit names were changed
* to avoid collisions with the existing LO transformer library.
* Original SHA256: dddee45249fc7c66b4bc542efb18175b96bf288a64ec68d7e1ff54034a6a6736
* ETC1-1-13TR: reciprocal passive rational small-signal macromodel.
* UNOFFICIAL; supplied MACOM S4P measured 2014-04-11.
* Use: 97.7-118.7MHz LO; fit measured points 4.5-588.6225MHz.
* NOT a DC, saturation, noise, temperature or power-handling model.
* Order: physical pins 1 2 3 4 5, then measurement reference REF.
* Pin 4 unused/NC. REF is separate, normally circuit ground.
* S4P ports 1,2,3,4 -> physical pins 2,3,5,1.
* R1..R4=50 ohm are wave reference impedances, NOT extra terminal loads.
* V1..V4 sense port current; Gd/Fd implement feedthrough matrix D.
* Cx/Rp/Gp implement pole states; Gr implements pole residues.
* Coefficients are mathematical states, NOT measured winding R/L/C.
* State coordinates scaled 1e9 to improve numerical conditioning.
* See README.md and VALIDATION.md for limitations and measured errors.
.SUBCKT AD43RF_ETC1_1_13TR P1 P2 P3 P4 P5 REF
XCORE P2 REF P3 REF P5 REF P1 REF AD43RF_ETC_CORE
.ENDS AD43RF_ETC1_1_13TR

* EQUIVALENT CIRCUIT FOR VECTOR FITTED S-MATRIX
* Created using scikit-rf vectorFitting.py
*
.SUBCKT AD43RF_ETC_CORE p1 p1_ref p2 p2_ref p3 p3_ref p4 p4_ref
*
* Port network for port 1
V1 p1 s1 0
R1 s1 p1_ref 50.0
Gd1_1 p1_ref s1 p1 p1_ref 0.004222339159477918
Fd1_1 p1_ref s1 V1 0.2111169579738959
Gr1_re_1_1 p1_ref s1 x1_re_a1 0 -0.51566424728879445
Gr1_im_1_1 p1_ref s1 x1_im_a1 0 -0.873550754004358
Gr2_1_1 p1_ref s1 x2_a1 0 0.28826555858644726
Gr3_1_1 p1_ref s1 x3_a1 0 0.016075751437363547
Gr4_1_1 p1_ref s1 x4_a1 0 -0.0076190322807268684
Gr5_1_1 p1_ref s1 x5_a1 0 -0.00099174384605247743
Gr6_re_1_1 p1_ref s1 x6_re_a1 0 -0.00050744963170298548
Gr6_im_1_1 p1_ref s1 x6_im_a1 0 0.001385792428812718
Gd1_2 p1_ref s1 p2 p2_ref 0.004449655393383214
Fd1_2 p1_ref s1 V2 0.22248276966916075
Gr1_re_1_2 p1_ref s1 x1_re_a2 0 -1.686349962384291
Gr1_im_1_2 p1_ref s1 x1_im_a2 0 -2.3255411933086392
Gr2_1_2 p1_ref s1 x2_a2 0 0.43044201179757219
Gr3_1_2 p1_ref s1 x3_a2 0 -0.024258173763568119
Gr4_1_2 p1_ref s1 x4_a2 0 0.0026278830951809852
Gr5_1_2 p1_ref s1 x5_a2 0 0.001031784144136433
Gr6_re_1_2 p1_ref s1 x6_re_a2 0 0.00050644347276444714
Gr6_im_1_2 p1_ref s1 x6_im_a2 0 -0.0013904144731231337
Gd1_3 p1_ref s1 p3 p3_ref -0.0023311383939705436
Fd1_3 p1_ref s1 V3 -0.11655691969852719
Gr1_re_1_3 p1_ref s1 x1_re_a3 0 1.7201471359607154
Gr1_im_1_3 p1_ref s1 x1_im_a3 0 2.6517868323731686
Gr2_1_3 p1_ref s1 x2_a3 0 -0.28459788604858632
Gr3_1_3 p1_ref s1 x3_a3 0 -0.011136647206145081
Gr4_1_3 p1_ref s1 x4_a3 0 0.0050262407649352423
Gr5_1_3 p1_ref s1 x5_a3 0 0.00089053806557840075
Gr6_re_1_3 p1_ref s1 x6_re_a3 0 0.00051135932614399925
Gr6_im_1_3 p1_ref s1 x6_im_a3 0 -0.0013765283861814728
Gd1_4 p1_ref s1 p4 p4_ref -0.004044161851527757
Fd1_4 p1_ref s1 V4 -0.20220809257638786
Gr1_re_1_4 p1_ref s1 x1_re_a4 0 2.1711000957384599
Gr1_im_1_4 p1_ref s1 x1_im_a4 0 -0.097962265694256201
Gr2_1_4 p1_ref s1 x2_a4 0 -0.27244941023124519
Gr3_1_4 p1_ref s1 x3_a4 0 0.0031902069734651398
Gr4_1_4 p1_ref s1 x4_a4 0 0.0012527132415335541
Gr5_1_4 p1_ref s1 x5_a4 0 -0.00097128665766718528
Gr6_re_1_4 p1_ref s1 x6_re_a4 0 -0.00050713567690988137
Gr6_im_1_4 p1_ref s1 x6_im_a4 0 0.0013855708207961895
*
* State networks driven by port 1
Cx1_re_a1 x1_re_a1 0 1.0000000000000001e-09
Gx1_re_a1 0 x1_re_a1 p1 p1_ref 0.1414213562373095
Fx1_re_a1 0 x1_re_a1 V1 7.0710678118654755
Rp1_re_re_a1 0 x1_re_a1 0.086020575065590729
Gp1_re_im_a1 0 x1_re_a1 x1_im_a1 0 9.5808488915541261
Cx1_im_a1 x1_im_a1 0 1.0000000000000001e-09
Gp1_im_re_a1 0 x1_im_a1 x1_re_a1 0 -9.5808488915541261
Rp1_im_im_a1 0 x1_im_a1 0.086020575065590729
Cx2_a1 x2_a1 0 1.0000000000000001e-09
Gx2_a1 0 x2_a1 p1 p1_ref 0.07071067811865475
Fx2_a1 0 x2_a1 V1 3.5355339059327378
Rp2_a1 0 x2_a1 0.16792622128112469
Cx3_a1 x3_a1 0 1.0000000000000001e-09
Gx3_a1 0 x3_a1 p1 p1_ref 0.07071067811865475
Fx3_a1 0 x3_a1 V1 3.5355339059327378
Rp3_a1 0 x3_a1 0.31993039811218243
Cx4_a1 x4_a1 0 1.0000000000000001e-09
Gx4_a1 0 x4_a1 p1 p1_ref 0.07071067811865475
Fx4_a1 0 x4_a1 V1 3.5355339059327378
Rp4_a1 0 x4_a1 0.57237443440161984
Cx5_a1 x5_a1 0 1.0000000000000001e-09
Gx5_a1 0 x5_a1 p1 p1_ref 0.07071067811865475
Fx5_a1 0 x5_a1 V1 3.5355339059327378
Rp5_a1 0 x5_a1 6.61926446067194
Cx6_re_a1 x6_re_a1 0 1.0000000000000001e-09
Gx6_re_a1 0 x6_re_a1 p1 p1_ref 0.1414213562373095
Fx6_re_a1 0 x6_re_a1 V1 7.0710678118654755
Rp6_re_re_a1 0 x6_re_a1 66.92826047341832
Gp6_re_im_a1 0 x6_re_a1 x6_im_a1 0 0.0058308942354070564
Cx6_im_a1 x6_im_a1 0 1.0000000000000001e-09
Gp6_im_re_a1 0 x6_im_a1 x6_re_a1 0 -0.0058308942354070564
Rp6_im_im_a1 0 x6_im_a1 66.92826047341832
*
* Port network for port 2
V2 p2 s2 0
R2 s2 p2_ref 50.0
Gd2_1 p2_ref s2 p1 p1_ref 0.004449655393383214
Fd2_1 p2_ref s2 V1 0.22248276966916075
Gr1_re_2_1 p2_ref s2 x1_re_a1 0 -1.6863499623842908
Gr1_im_2_1 p2_ref s2 x1_im_a1 0 -2.3255411933086392
Gr2_2_1 p2_ref s2 x2_a1 0 0.43044201179757219
Gr3_2_1 p2_ref s2 x3_a1 0 -0.024258173763568015
Gr4_2_1 p2_ref s2 x4_a1 0 0.0026278830951809496
Gr5_2_1 p2_ref s2 x5_a1 0 0.0010317841441364304
Gr6_re_2_1 p2_ref s2 x6_re_a1 0 0.00050644347276444768
Gr6_im_2_1 p2_ref s2 x6_im_a1 0 -0.0013904144731231329
Gd2_2 p2_ref s2 p2 p2_ref 0.003840858749935971
Fd2_2 p2_ref s2 V2 0.19204293749679854
Gr1_re_2_2 p2_ref s2 x1_re_a2 0 -0.47506521715272498
Gr1_im_2_2 p2_ref s2 x1_im_a2 0 -0.93177611448306608
Gr2_2_2 p2_ref s2 x2_a2 0 0.27069726691505841
Gr3_2_2 p2_ref s2 x3_a2 0 0.011631774365872474
Gr4_2_2 p2_ref s2 x4_a2 0 -0.0064995552619761575
Gr5_2_2 p2_ref s2 x5_a2 0 -0.00099451779818583307
Gr6_re_2_2 p2_ref s2 x6_re_a2 0 -0.00051007912905708032
Gr6_im_2_2 p2_ref s2 x6_im_a2 0 0.0013870307637547799
Gd2_3 p2_ref s2 p3 p3_ref -0.003809808247212515
Fd2_3 p2_ref s2 V3 -0.19049041236062575
Gr1_re_2_3 p2_ref s2 x1_re_a3 0 2.108890433187617
Gr1_im_2_3 p2_ref s2 x1_im_a3 0 -0.14935472649624854
Gr2_2_3 p2_ref s2 x2_a3 0 -0.2965673682050855
Gr3_2_3 p2_ref s2 x3_a3 0 0.012444238343727917
Gr4_2_3 p2_ref s2 x4_a3 0 0.00077852431237787774
Gr5_2_3 p2_ref s2 x5_a3 0 -0.00094012743915932286
Gr6_re_2_3 p2_ref s2 x6_re_a3 0 -0.00050950689017216239
Gr6_im_2_3 p2_ref s2 x6_im_a3 0 0.0013838595241472051
Gd2_4 p2_ref s2 p4 p4_ref -0.00256936377998844
Fd2_4 p2_ref s2 V4 -0.128468188999422
Gr1_re_2_4 p2_ref s2 x1_re_a4 0 1.7133905261763445
Gr1_im_2_4 p2_ref s2 x1_im_a4 0 2.6654183732286088
Gr2_2_4 p2_ref s2 x2_a4 0 -0.25719886298450828
Gr3_2_4 p2_ref s2 x3_a4 0 -0.0087016447138094592
Gr4_2_4 p2_ref s2 x4_a4 0 0.0046185917143721743
Gr5_2_4 p2_ref s2 x5_a4 0 0.00088364179042945388
Gr6_re_2_4 p2_ref s2 x6_re_a4 0 0.00051366254012040675
Gr6_im_2_4 p2_ref s2 x6_im_a4 0 -0.0013758015074605272
*
* State networks driven by port 2
Cx1_re_a2 x1_re_a2 0 1.0000000000000001e-09
Gx1_re_a2 0 x1_re_a2 p2 p2_ref 0.1414213562373095
Fx1_re_a2 0 x1_re_a2 V2 7.0710678118654755
Rp1_re_re_a2 0 x1_re_a2 0.086020575065590729
Gp1_re_im_a2 0 x1_re_a2 x1_im_a2 0 9.5808488915541261
Cx1_im_a2 x1_im_a2 0 1.0000000000000001e-09
Gp1_im_re_a2 0 x1_im_a2 x1_re_a2 0 -9.5808488915541261
Rp1_im_im_a2 0 x1_im_a2 0.086020575065590729
Cx2_a2 x2_a2 0 1.0000000000000001e-09
Gx2_a2 0 x2_a2 p2 p2_ref 0.07071067811865475
Fx2_a2 0 x2_a2 V2 3.5355339059327378
Rp2_a2 0 x2_a2 0.16792622128112469
Cx3_a2 x3_a2 0 1.0000000000000001e-09
Gx3_a2 0 x3_a2 p2 p2_ref 0.07071067811865475
Fx3_a2 0 x3_a2 V2 3.5355339059327378
Rp3_a2 0 x3_a2 0.31993039811218243
Cx4_a2 x4_a2 0 1.0000000000000001e-09
Gx4_a2 0 x4_a2 p2 p2_ref 0.07071067811865475
Fx4_a2 0 x4_a2 V2 3.5355339059327378
Rp4_a2 0 x4_a2 0.57237443440161984
Cx5_a2 x5_a2 0 1.0000000000000001e-09
Gx5_a2 0 x5_a2 p2 p2_ref 0.07071067811865475
Fx5_a2 0 x5_a2 V2 3.5355339059327378
Rp5_a2 0 x5_a2 6.61926446067194
Cx6_re_a2 x6_re_a2 0 1.0000000000000001e-09
Gx6_re_a2 0 x6_re_a2 p2 p2_ref 0.1414213562373095
Fx6_re_a2 0 x6_re_a2 V2 7.0710678118654755
Rp6_re_re_a2 0 x6_re_a2 66.92826047341832
Gp6_re_im_a2 0 x6_re_a2 x6_im_a2 0 0.0058308942354070564
Cx6_im_a2 x6_im_a2 0 1.0000000000000001e-09
Gp6_im_re_a2 0 x6_im_a2 x6_re_a2 0 -0.0058308942354070564
Rp6_im_im_a2 0 x6_im_a2 66.92826047341832
*
* Port network for port 3
V3 p3 s3 0
R3 s3 p3_ref 50.0
Gd3_1 p3_ref s3 p1 p1_ref -0.0023311383939705436
Fd3_1 p3_ref s3 V1 -0.11655691969852719
Gr1_re_3_1 p3_ref s3 x1_re_a1 0 1.7201471359607154
Gr1_im_3_1 p3_ref s3 x1_im_a1 0 2.6517868323731686
Gr2_3_1 p3_ref s3 x2_a1 0 -0.28459788604858638
Gr3_3_1 p3_ref s3 x3_a1 0 -0.011136647206145042
Gr4_3_1 p3_ref s3 x4_a1 0 0.0050262407649352336
Gr5_3_1 p3_ref s3 x5_a1 0 0.00089053806557840291
Gr6_re_3_1 p3_ref s3 x6_re_a1 0 0.00051135932614399936
Gr6_im_3_1 p3_ref s3 x6_im_a1 0 -0.0013765283861814717
Gd3_2 p3_ref s3 p2 p2_ref -0.003809808247212515
Fd3_2 p3_ref s3 V2 -0.19049041236062575
Gr1_re_3_2 p3_ref s3 x1_re_a2 0 2.108890433187617
Gr1_im_3_2 p3_ref s3 x1_im_a2 0 -0.14935472649624842
Gr2_3_2 p3_ref s3 x2_a2 0 -0.29656736820508528
Gr3_3_2 p3_ref s3 x3_a2 0 0.012444238343727765
Gr4_3_2 p3_ref s3 x4_a2 0 0.0007785243123779312
Gr5_3_2 p3_ref s3 x5_a2 0 -0.00094012743915932318
Gr6_re_3_2 p3_ref s3 x6_re_a2 0 -0.00050950689017216261
Gr6_im_3_2 p3_ref s3 x6_im_a2 0 0.0013838595241472055
Gd3_3 p3_ref s3 p3 p3_ref 0.0031786290211065927
Fd3_3 p3_ref s3 V3 0.15893145105532963
Gr1_re_3_3 p3_ref s3 x1_re_a3 0 -0.54841536490144549
Gr1_im_3_3 p3_ref s3 x1_im_a3 0 -0.89878489719824661
Gr2_3_3 p3_ref s3 x2_a3 0 0.3989335796679892
Gr3_3_3 p3_ref s3 x3_a3 0 0.00091958133606977134
Gr4_3_3 p3_ref s3 x4_a3 0 -0.0045420980824808239
Gr5_3_3 p3_ref s3 x5_a3 0 -0.00094967589591027943
Gr6_re_3_3 p3_ref s3 x6_re_a3 0 -0.00051107491827704786
Gr6_im_3_3 p3_ref s3 x6_im_a3 0 0.0013754870379579182
Gd3_4 p3_ref s3 p4 p4_ref 0.0036233946096939553
Fd3_4 p3_ref s3 V4 0.18116973048469778
Gr1_re_3_4 p3_ref s3 x1_re_a4 0 -1.3278692286267828
Gr1_im_3_4 p3_ref s3 x1_im_a4 0 -2.0500675962658956
Gr2_3_4 p3_ref s3 x2_a4 0 0.42300507816006822
Gr3_3_4 p3_ref s3 x3_a4 0 -0.025153122502644863
Gr4_3_4 p3_ref s3 x4_a4 0 0.002783815973713705
Gr5_3_4 p3_ref s3 x5_a4 0 0.0010041244048058515
Gr6_re_3_4 p3_ref s3 x6_re_a4 0 0.00050875493394417443
Gr6_im_3_4 p3_ref s3 x6_im_a4 0 -0.0013797650361336185
*
* State networks driven by port 3
Cx1_re_a3 x1_re_a3 0 1.0000000000000001e-09
Gx1_re_a3 0 x1_re_a3 p3 p3_ref 0.1414213562373095
Fx1_re_a3 0 x1_re_a3 V3 7.0710678118654755
Rp1_re_re_a3 0 x1_re_a3 0.086020575065590729
Gp1_re_im_a3 0 x1_re_a3 x1_im_a3 0 9.5808488915541261
Cx1_im_a3 x1_im_a3 0 1.0000000000000001e-09
Gp1_im_re_a3 0 x1_im_a3 x1_re_a3 0 -9.5808488915541261
Rp1_im_im_a3 0 x1_im_a3 0.086020575065590729
Cx2_a3 x2_a3 0 1.0000000000000001e-09
Gx2_a3 0 x2_a3 p3 p3_ref 0.07071067811865475
Fx2_a3 0 x2_a3 V3 3.5355339059327378
Rp2_a3 0 x2_a3 0.16792622128112469
Cx3_a3 x3_a3 0 1.0000000000000001e-09
Gx3_a3 0 x3_a3 p3 p3_ref 0.07071067811865475
Fx3_a3 0 x3_a3 V3 3.5355339059327378
Rp3_a3 0 x3_a3 0.31993039811218243
Cx4_a3 x4_a3 0 1.0000000000000001e-09
Gx4_a3 0 x4_a3 p3 p3_ref 0.07071067811865475
Fx4_a3 0 x4_a3 V3 3.5355339059327378
Rp4_a3 0 x4_a3 0.57237443440161984
Cx5_a3 x5_a3 0 1.0000000000000001e-09
Gx5_a3 0 x5_a3 p3 p3_ref 0.07071067811865475
Fx5_a3 0 x5_a3 V3 3.5355339059327378
Rp5_a3 0 x5_a3 6.61926446067194
Cx6_re_a3 x6_re_a3 0 1.0000000000000001e-09
Gx6_re_a3 0 x6_re_a3 p3 p3_ref 0.1414213562373095
Fx6_re_a3 0 x6_re_a3 V3 7.0710678118654755
Rp6_re_re_a3 0 x6_re_a3 66.92826047341832
Gp6_re_im_a3 0 x6_re_a3 x6_im_a3 0 0.0058308942354070564
Cx6_im_a3 x6_im_a3 0 1.0000000000000001e-09
Gp6_im_re_a3 0 x6_im_a3 x6_re_a3 0 -0.0058308942354070564
Rp6_im_im_a3 0 x6_im_a3 66.92826047341832
*
* Port network for port 4
V4 p4 s4 0
R4 s4 p4_ref 50.0
Gd4_1 p4_ref s4 p1 p1_ref -0.004044161851527757
Fd4_1 p4_ref s4 V1 -0.20220809257638786
Gr1_re_4_1 p4_ref s4 x1_re_a1 0 2.1711000957384599
Gr1_im_4_1 p4_ref s4 x1_im_a1 0 -0.097962265694256201
Gr2_4_1 p4_ref s4 x2_a1 0 -0.27244941023124536
Gr3_4_1 p4_ref s4 x3_a1 0 0.0031902069734652673
Gr4_4_1 p4_ref s4 x4_a1 0 0.0012527132415334975
Gr5_4_1 p4_ref s4 x5_a1 0 -0.00097128665766718387
Gr6_re_4_1 p4_ref s4 x6_re_a1 0 -0.00050713567690988137
Gr6_im_4_1 p4_ref s4 x6_im_a1 0 0.0013855708207961908
Gd4_2 p4_ref s4 p2 p2_ref -0.00256936377998844
Fd4_2 p4_ref s4 V2 -0.128468188999422
Gr1_re_4_2 p4_ref s4 x1_re_a2 0 1.7133905261763445
Gr1_im_4_2 p4_ref s4 x1_im_a2 0 2.6654183732286088
Gr2_4_2 p4_ref s4 x2_a2 0 -0.25719886298450828
Gr3_4_2 p4_ref s4 x3_a2 0 -0.0087016447138094487
Gr4_4_2 p4_ref s4 x4_a2 0 0.004618591714372176
Gr5_4_2 p4_ref s4 x5_a2 0 0.00088364179042945237
Gr6_re_4_2 p4_ref s4 x6_re_a2 0 0.00051366254012040697
Gr6_im_4_2 p4_ref s4 x6_im_a2 0 -0.0013758015074605257
Gd4_3 p4_ref s4 p3 p3_ref 0.0036233946096939553
Fd4_3 p4_ref s4 V3 0.18116973048469778
Gr1_re_4_3 p4_ref s4 x1_re_a3 0 -1.3278692286267835
Gr1_im_4_3 p4_ref s4 x1_im_a3 0 -2.0500675962658956
Gr2_4_3 p4_ref s4 x2_a3 0 0.42300507816006833
Gr3_4_3 p4_ref s4 x3_a3 0 -0.025153122502644728
Gr4_4_3 p4_ref s4 x4_a3 0 0.002783815973713646
Gr5_4_3 p4_ref s4 x5_a3 0 0.0010041244048058548
Gr6_re_4_3 p4_ref s4 x6_re_a3 0 0.00050875493394417421
Gr6_im_4_3 p4_ref s4 x6_im_a3 0 -0.0013797650361336187
Gd4_4 p4_ref s4 p4 p4_ref 0.004201339632899665
Fd4_4 p4_ref s4 V4 0.21006698164498327
Gr1_re_4_4 p4_ref s4 x1_re_a4 0 -0.6817474320014858
Gr1_im_4_4 p4_ref s4 x1_im_a4 0 -1.0365966656881005
Gr2_4_4 p4_ref s4 x2_a4 0 0.30160149366394279
Gr3_4_4 p4_ref s4 x3_a4 0 0.018021845638613466
Gr4_4_4 p4_ref s4 x4_a4 0 -0.0071836570539318498
Gr5_4_4 p4_ref s4 x5_a4 0 -0.00093856332963425013
Gr6_re_4_4 p4_ref s4 x6_re_a4 0 -0.00051387742795087703
Gr6_im_4_4 p4_ref s4 x6_im_a4 0 0.0013704387077749767
*
* State networks driven by port 4
Cx1_re_a4 x1_re_a4 0 1.0000000000000001e-09
Gx1_re_a4 0 x1_re_a4 p4 p4_ref 0.1414213562373095
Fx1_re_a4 0 x1_re_a4 V4 7.0710678118654755
Rp1_re_re_a4 0 x1_re_a4 0.086020575065590729
Gp1_re_im_a4 0 x1_re_a4 x1_im_a4 0 9.5808488915541261
Cx1_im_a4 x1_im_a4 0 1.0000000000000001e-09
Gp1_im_re_a4 0 x1_im_a4 x1_re_a4 0 -9.5808488915541261
Rp1_im_im_a4 0 x1_im_a4 0.086020575065590729
Cx2_a4 x2_a4 0 1.0000000000000001e-09
Gx2_a4 0 x2_a4 p4 p4_ref 0.07071067811865475
Fx2_a4 0 x2_a4 V4 3.5355339059327378
Rp2_a4 0 x2_a4 0.16792622128112469
Cx3_a4 x3_a4 0 1.0000000000000001e-09
Gx3_a4 0 x3_a4 p4 p4_ref 0.07071067811865475
Fx3_a4 0 x3_a4 V4 3.5355339059327378
Rp3_a4 0 x3_a4 0.31993039811218243
Cx4_a4 x4_a4 0 1.0000000000000001e-09
Gx4_a4 0 x4_a4 p4 p4_ref 0.07071067811865475
Fx4_a4 0 x4_a4 V4 3.5355339059327378
Rp4_a4 0 x4_a4 0.57237443440161984
Cx5_a4 x5_a4 0 1.0000000000000001e-09
Gx5_a4 0 x5_a4 p4 p4_ref 0.07071067811865475
Fx5_a4 0 x5_a4 V4 3.5355339059327378
Rp5_a4 0 x5_a4 6.61926446067194
Cx6_re_a4 x6_re_a4 0 1.0000000000000001e-09
Gx6_re_a4 0 x6_re_a4 p4 p4_ref 0.1414213562373095
Fx6_re_a4 0 x6_re_a4 V4 7.0710678118654755
Rp6_re_re_a4 0 x6_re_a4 66.92826047341832
Gp6_re_im_a4 0 x6_re_a4 x6_im_a4 0 0.0058308942354070564
Cx6_im_a4 x6_im_a4 0 1.0000000000000001e-09
Gp6_im_re_a4 0 x6_im_a4 x6_re_a4 0 -0.0058308942354070564
Rp6_im_im_a4 0 x6_im_a4 66.92826047341832
.ENDS AD43RF_ETC_CORE
