# December 24–25 offline backport (iOS)

Backport the default scene transition guard from mr-finster/vf1-recomp@1014c95f (hold bare sky after black until the stage joins; preserve the existing cut handling). No new smooth-camera interpolation, HD sky, or costume support.

The last device-confirmed colour/iOS source was used as baseline (169b8343b959128a5b8a0c03d935f1f7ccf7e2d9). That iOS port did not have the desktop Practice mode, so Guard→Counter, the phantom-hit fixes, the VF2 Counter Hit Practice stall and Secret Akira dummy fixes, and the VF1 Practice replay change were not independently applicable. No expansion to online, Kids, Team Battle, optional rendering or costumes. No game input archive is used by CI; device gameplay needs separate verification.
