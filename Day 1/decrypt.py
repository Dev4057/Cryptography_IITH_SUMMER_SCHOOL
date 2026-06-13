
def decrypt_caesar(ciphertext, shift_forward):
    plaintext = ""
    
    for char in ciphertext:
        # Check if the character is a letter
        if char.isalpha():
            # Determine the starting ASCII number (65 for 'A', 97 for 'a')
            base = ord('A') if char.isupper() else ord('a')
            
            # 1. ord(char) - base: Turns the letter into a number from 0 to 25
            # 2. + shift_forward: Shifts the letter
            # 3. % 26: The modulo wraps it around if it goes past 'Z'
            new_char_number = (ord(char) - base + shift_forward) % 26
            
            # chr() turns the new number back into a letter
            plaintext += chr(new_char_number + base)
        else:
            # If it's a space or punctuation, just add it without changing it
            plaintext += char
            
    return plaintext



def test_decrypt(ciphertext, expected_plaintext, shift_forward):{

}

# The ciphertext we want to crack
encrypted_text = "GSRH RH Z HVXIVG NVHHZTV"



# Based on our anchor testing, we know we need to shift forward by 4
shift_value = 25

print("Decrypted Text:\n")
print(decrypt_caesar(encrypted_text, shift_value))