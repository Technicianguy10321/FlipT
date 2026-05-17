## Encrypted USB

FlipT does not trust USB cables or USB hosts.

A malicious USB cable may include a passive data logger. Therefore, FlipT must not send wallet commands, addresses, xpubs, transaction details, or signed transaction data in plaintext.

After pairing, every command must be encrypted and authenticated.

## Man-in-the-middle protection

Encryption alone is not enough.

FlipT must display a pairing code on the Flipper screen. The PC client must show the same code. The user must verify the code and hold OK on the Flipper to complete pairing.

## Hostile PC warning

Encrypted USB does not make a compromised PC safe.

The PC can still build a malicious transaction request. FlipT protects the user by showing the real destination address, amount, and fee on the Flipper screen before signing.
