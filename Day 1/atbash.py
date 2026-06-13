def atbash_cipher(text):
    # The normal alphabet
    standard_abc = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    # The mirrored alphabet
    reversed_abc = "ZYXWVUTSRQPONMLKJIHGFEDCBA"
    
    result = ""
    
    # We will convert everything to uppercase to make it easy
    for char in text.upper():
        if char in standard_abc:
            # Find the position of the letter in the normal alphabet
            position = standard_abc.index(char)
            # Grab the letter at that exact same position in the reversed alphabet
            result += reversed_abc[position]
        else:
            # Keep spaces and punctuation the same
            result += char 
            
    return result

# The ciphertext
# encrypted_text = "GSRH RH Z HVXIVG NVHHZTV"
encrypted_text = "Xibkgltizksb rh gsv hxrvmxv lu hvxfirmt rmulinzgrlm yb gizmhulinrmt rg rmgl z ulin gszg rh wruurxfog gl fmwvihgzmw drgslfg gsv kilkvi pvb. Xozhhrxzo xrksvih hfxs zh gsv Zgyzhs xrksvi kilerwv z hrnkov rmgilwfxgrlm gl gsv xlmxvkgh lu vmxibkgrlm zmw wvxibkgrlm. Zogslfts rg luuvih orggov kizxgrxzo hvxfirgb, rg ivnzrmh zm rnkligzmg vwfxzgrlmzo gllo uli hgfwbrmt gsv srhglib zmw velofgrlm lu xibkgltizksrx gvxsmrjfvh"

# Because Atbash is a mirror, we use the same function to decrypt!
print("Decrypted Text:\n")
print(atbash_cipher(encrypted_text))









