def encrypt_affine(plaintext, a, b):
    alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    ciphertext = ""
    
    for char in plaintext.upper():
        if char in alphabet:
            # 1. Find the original letter's number (x)
            x = alphabet.index(char)
            
            # 2. Apply the Affine Encryption Formula: (a * x + b) mod 26
            new_position = (a * x + b) % 26
            
            # 3. Add the encrypted letter to the result
            ciphertext += alphabet[new_position]
        else:
            # Keep spaces and punctuation as they are
            ciphertext += char
            
    return ciphertext

# Your keys
multiplier_key = 5
shift_key = 8

# The plaintext we just decoded!
text = "CRYPTOGRAPHY IS THE SMIENME GF SECURINK INFGRZTTIGN BQ TRZNSFGRZINX IT INTG Z FGRZ THZT IS YIFFIMCKT TG KNYERSTZNY AITHGKT THE CRGRER PEQ. CFZSSICZF CIRHERS SKCH ZS THE ZFFINE CIRHER HRGUIYE Z SIZMFE INTRGYKCTIGN TG THE CGNCERTS GF ENCRQMTIGN ZNE YECRQMTIGN"

print("Encrypted Text:\n")
print(encrypt_affine(text, multiplier_key, shift_key))