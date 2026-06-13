#include <iostream>
#include <string>
#include <cctype>

// Function to decrypt a Caesar Cipher
std::string decryptCaesar(const std::string& ciphertext, int shift) {
    std::string plaintext = "";
    
    for (char c : ciphertext) {
        if (isalpha(c)) {
            // Determine if the letter is uppercase or lowercase
            char base = isupper(c) ? 'A' : 'a';
            
            // Reverse the shift. The,m +26 prevents negative numbers before the modulo.
            char decryptedChar = (char)(((c - base - shift + 26) % 26) + base);
            plaintext += decryptedChar;
        } else {
            // Leave spaces and punctuation as they are
            plaintext += c;
        }
    }
    
    return plaintext;
}

int main() {
    // Your exact ciphertext
    std::string encryptedText = "Ynulpkcnwlddu eo w bqjzwiajpwh pkkh ej ejbkniwpekj oayqnepu. Ep dahlo lnkpayp iaoowcao bnki qjwqpdknevaz wyyaoo xu pnwjobkniejc lhwej pazp ejpk wj qjnawzwxha bkni. Whpdkqcd ikzanj yeldano wna iqyd ikna ykilhaz, deopkneywh oydaiao oqyd wo pda odebp yeldan naiwej qoabqh bkn hawnjejc pda xwoeyo kb ajynulpekj wjz ynulpwjwhuoeo";
    
    // The key required to unlock it
    int shiftValue = -4;
    
    std::cout << "Decrypted Text:\n\n" << decryptCaesar(encryptedText, shiftValue) << std::endl;
    
    return 0;
}