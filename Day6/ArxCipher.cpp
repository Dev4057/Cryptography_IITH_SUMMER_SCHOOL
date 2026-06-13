#include <iostream>
#include <iomanip>
#include <cstdint>
#include <vector>
#include <string>

// ========================================================================
// --- HELPER FUNCTIONS ---
// ========================================================================

// The ARX Left Rotation Helper
uint32_t rotl(uint32_t value, int shift) {
    return (value << shift) | (value >> (32 - shift));
}

// Helper function to print the matrix nicely
void print_matrix(const uint32_t matrix[16], const std::string& title) {
    std::cout << "--- " << title << " ---\n";
    for (int i = 0; i < 16; ++i) {
        std::cout << "0x" << std::setfill('0') << std::setw(8) << std::hex << matrix[i] << "  ";
        if ((i + 1) % 4 == 0) std::cout << "\n";
    }
    std::cout << "\n";
}

// ========================================================================
// --- THE SALSA20 ENGINE ---
// ========================================================================

// The Quarter-Round Blender
void quarter_round(uint32_t& a, uint32_t& b, uint32_t& c, uint32_t& d) {
    = rotl(a + d, 7);b ^
    c ^= rotl(b + a, 9);
    d ^= rotl(c + b, 13);
    a ^= rotl(d + c, 18);
}

// The modified 2-Round Debug Engine
void salsa20_block(uint32_t keystream_out[16], const uint32_t original_state[16]) {
    uint32_t x[16];
    
    // Step 1: Copy the original pristine state
    for (int i = 0; i < 16; ++i) {
        x[i] = original_state[i];
    }

    std::cout << "\n[*] Starting Debug: 2-Round Salsa20 Execution...\n\n";
    print_matrix(x, "INITIAL STATE (Unscrambled)");

    // ==========================================================
    // ROUND 1: The Column Shuffling (Vertical)
    // ==========================================================
    quarter_round(x[0], x[4], x[8],  x[12]); // Column 0
    quarter_round(x[5], x[9], x[13], x[1]);  // Column 1 
    quarter_round(x[10], x[14], x[2], x[6]); // Column 2 
    quarter_round(x[15], x[3], x[7], x[11]); // Column 3 

    // Pause and print the results of Round 1
    print_matrix(x, "STATE AFTER ROUND 1 (Columns Scrambled)");

    // ==========================================================
    // ROUND 2: The Row Shuffling (Horizontal)
    // ==========================================================
    quarter_round(x[0], x[1], x[2],  x[3]);  // Row 0
    quarter_round(x[5], x[6], x[7],  x[4]);  // Row 1 
    quarter_round(x[10], x[11], x[8], x[9]); // Row 2 
    quarter_round(x[15], x[12], x[13], x[14]);// Row 3 

    // Pause and print the results of Round 2
    print_matrix(x, "STATE AFTER ROUND 2 (Rows Scrambled)");

    // Step 3: The Final Addition (Z = X + X_n)
    // Add the highly scrambled matrix back to the original pristine matrix
    for (int i = 0; i < 16; ++i) {
        keystream_out[i] = x[i] + original_state[i];
    }
}

// ========================================================================
// --- MAIN EXECUTION ---
// ========================================================================

int main() {
    // Phase 1: Engine Setup
    const uint32_t initial_state[16] = {
        0x61707865, 0x04030201, 0x08070605, 0x0c0b0a09,
        0x100f0e0d, 0x3320646e, 0x01040103, 0x06020905,
        0x00000007, 0x00000000, 0x79622d32, 0x14131211,
        0x18171615, 0x1c1b1a19, 0x201f1e1d, 0x6b206574
    };

    uint32_t keystream[16];

    // Run the engine
    salsa20_block(keystream, initial_state);
    
    print_matrix(keystream, "FINAL KEYSTREAM Z (Ready for XOR)");

    // ========================================================================
    // Phase 2: The XOR Encryption & Decryption
    // ========================================================================
    
    std::string plaintext = "Devang Gandhi";

    std::cout << "[*] Chopping 32-bit Keystream into 8-bit bytes...\n";

    // 1. Break the 16 words (32-bit) into 64 individual bytes (8-bit)
    uint8_t keystream_bytes[64];
    for (int i = 0; i < 16; i++) {
        keystream_bytes[i * 4 + 0] = (keystream[i] >> 0) & 0xFF;  // Byte 1
        keystream_bytes[i * 4 + 1] = (keystream[i] >> 8) & 0xFF;  // Byte 2
        keystream_bytes[i * 4 + 2] = (keystream[i] >> 16) & 0xFF; // Byte 3
        keystream_bytes[i * 4 + 3] = (keystream[i] >> 24) & 0xFF; // Byte 4
    }

    // 2. ENCRYPTION (Plaintext XOR Keystream)
    std::cout << "[*] Target Plaintext: " << plaintext << "\n";
    std::cout << "[*] Executing XOR Collision (Encryption)...\n\n";
    
    std::vector<uint8_t> ciphertext;
    std::cout << "--- FINAL CIPHERTEXT (Garbage Hex) ---\n";
    
    for (size_t i = 0; i < plaintext.length(); i++) {
        // The XOR Encryption
        uint8_t cipher_byte = plaintext[i] ^ keystream_bytes[i];
        ciphertext.push_back(cipher_byte);
        
        std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << (int)cipher_byte << " ";
    }
    std::cout << std::dec << "\n"; // Reset terminal formatting

    // 3. DECRYPTION (Ciphertext XOR Keystream)
    std::cout << "\n[*] Reversing the XOR Collision (Decryption)...\n\n";
    
    std::string decrypted_text = "";
    for (size_t i = 0; i < ciphertext.size(); i++) {
        // The XOR Decryption
        char plain_char = ciphertext[i] ^ keystream_bytes[i];
        decrypted_text += plain_char;
    }
    
    std::cout << "--- DECRYPTED MESSAGE ---\n";
    std::cout << decrypted_text << "\n\n";

    return 0;
}