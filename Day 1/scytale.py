import math

def encrypt_scytale(plaintext, num_rows):
    # 1. Clean the text (remove spaces, make uppercase)
    text = plaintext.replace(" ", "").upper()
    
    # 2. Figure out how many columns we need to make a rectangle
    num_cols = math.ceil(len(text) / num_rows)
    
    # 3. Add 'X' to the end if the message doesn't perfectly fill the grid
    while len(text) < (num_rows * num_cols):
        text += 'X'
        
    ciphertext = ""
    
    # 4. Read down the columns!
    for col in range(num_cols):
        for row in range(num_rows):
            # Mathematical trick to find the letter's position in the flat string
            index = (row * num_cols) + col
            ciphertext += text[index]
            
    return ciphertext

# Your message and key
message = "HELLOWORLD"
key_rows = 4

print("Encrypted Text:\n")
print(encrypt_scytale(message, key_rows))