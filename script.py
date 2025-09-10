#!/usr/bin/env python3
import math

# Challenge data
ciphertexts = [65, 102, 134, 26 ,18 ,7, 37, 18, 183]
n = 667
e = 3

# Extended Euclidean Algorithm
def egcd(a, b):
    if b == 0:
        return (a, 1, 0)
    g, x1, y1 = egcd(b, a % b)
    return (g, y1, x1 - (a // b) * y1)

# Modular inverse
def modinv(a, m):
    g, x, _ = egcd(a, m)
    if g != 1:
        raise Exception("No modular inverse")
    return x % m

# Factorize n (small semiprime)
def factor_semiprime(n):
    for i in range(2, int(math.isqrt(n)) + 1):
        if n % i == 0:
            return i, n // i
    raise Exception("Failed to factor n")

# Step 1: factor n
p, q = factor_semiprime(n)
phi = (p - 1) * (q - 1)

# Step 2: compute private exponent d
d = modinv(e, phi)

# Step 3: decrypt each ciphertext
message_chars = []
for c in ciphertexts:
    m = pow(c, d, n)
    message_chars.append(chr(m))

message = "".join(message_chars)
flag = f"flag{{{message}}}"

print("Decrypted message:", message)
print("Flag:", flag)
