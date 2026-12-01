/* =========================================================
   STORAGE HANDLER (PREFERENCES NON-VOLATILE MEMORY)
========================================================= */

/**
 * Commits the master Administrator account records to flash memory
 */
void saveAdminToStorage() {
    prefs.begin("admin", false); // Open namespace in read/write mode
    prefs.putString("name", adminName);
    prefs.putString("pass", adminPassword);
    prefs.putString("phone", adminPhone);
    prefs.putBool("reg", isAdminRegistered);
    prefs.end();
}

/**
 * Pulls the master Administrator profile settings back out of flash memory
 */
void loadAdminFromStorage() {
    prefs.begin("admin", true); // Open namespace in read-only mode
    adminName = prefs.getString("name", "");
    adminPassword = prefs.getString("pass", "");
    adminPhone = prefs.getString("phone", "");
    isAdminRegistered = prefs.getBool("reg", false);
    prefs.end();
}

/**
 * Resets the device to an uninitialized factory state by wiping flash memory
 */
void resetSystem() {
    prefs.begin("admin", false);
    prefs.clear();
    prefs.end();
    prefs.begin("users", false);
    prefs.clear();
    prefs.end();
}

/**
 * Saves the secondary user accounts database dynamically to storage memory arrays
 */
void saveUserDatabase() {
    prefs.begin("users", false);
    prefs.putInt("count", totalUsersCount);
    
    char nameKey[8];
    char passKey[8];
    
    for (int i = 0; i < totalUsersCount; i++) {
        // Construct unique tracking keys for each array index (e.g., u0n, u0p)
        snprintf(nameKey, sizeof(nameKey), "u%dn", i);
        snprintf(passKey, sizeof(passKey), "u%dp", i);
        
        prefs.putString(nameKey, currentUserNames[i]);
        prefs.putString(passKey, currentUserPasswords[i]);
    }
    prefs.end();
}

/**
 * Reloads the entire active user roster back from your non-volatile storage memory layout
 */
void loadUserDatabase() {
    prefs.begin("users", true);
    totalUsersCount = prefs.getInt("count", 0);
    
    char nameKey[8];
    char passKey[8];
    
    for (int i = 0; i < totalUsersCount; i++) {
        snprintf(nameKey, sizeof(nameKey), "u%dn", i);
        snprintf(passKey, sizeof(passKey), "u%dp", i);
        
        currentUserNames[i] = prefs.getString(nameKey, "Unknown");
        currentUserPasswords[i] = prefs.getString(passKey, "0000");
    }
    prefs.end();
}
