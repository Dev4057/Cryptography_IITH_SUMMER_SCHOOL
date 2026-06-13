def decrypt_affine(ciphertext, a, b):
    alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    plaintext = ""
    
    # Python's built-in way to calculate the modular inverse!
    # This automatically finds that the inverse of 5 mod 26 is 21.
    a_inv = pow(a, -1, 26)
    
    for char in ciphertext.upper():
        if char in alphabet:
            # 1. Find the ciphertext letter's number (y)
            y = alphabet.index(char)
            
            # 2. Apply the Decryption Formula: a_inv * (y - b) mod 26
            x = (a_inv * (y - b)) % 26
            
            # 3. Add the decrypted letter to the result
            plaintext += alphabet[x]
        else:
            # Keep spaces and punctuation as they are
            plaintext += char
            
    return plaintext

# Your keys
multiplier_key = 5
shift_key = 8

# The scrambled text
text = "SPYFZAMPIFRY WU ZRC UQWCVQC MH UCSEPWVG WVHMPDZZWMV NK ZPDVUHMPDWVT WZ WVZM D HMPD ZRDZ WU YWHHWQSGZ ZM GVYCPUZDVY IWZRMGZ ZRC SPMPCP FCK. SHDUUWSDH SWPRCPU UGSR DU ZRC DHHWVC SWPRCP RPMEWYC D UWDQHC WVZPMYGSZWMV ZM ZRC SMVSCPZU MH CVSPKQZWMV DVC YCSPKQZWMV"

print("Decrypted Text:\n")
print(decrypt_affine(text, multiplier_key, shift_key))