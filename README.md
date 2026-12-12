# Madeira VA48
Experimental early virtual address reservation for [Madeira v0.2.0](https://github.com/willfaust/Madeira/tree/v0.2.0). The workflow adapts the upstream GPLv3 build recipe. Changes to Wine virtual_ios.c follow its original LGPL-2.1-or-later license. The tests simulate placement only. The OS must actually provide a free 48 GiB range. Both jumbo-mb and jumbo-keep-mb must be 49152 to opt in.

Manual workflow on standard GitHub macOS runners. The resulting IPA is encrypted to the build recipient. For your own build replace recipient.pem with your public X.509 encryption certificate. Never commit a private key.
