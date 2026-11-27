int binarySearch(Kitap* dizi, int n, int arananID, int& adimSayisi) {
    int sol = 0;
    int sag = n - 1;
    adimSayisi = 0;

    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;

        if (dizi[orta].id == arananID) {
            return orta; // Bulundugu indeksi dondur
        }
        if (dizi[orta].id < arananID) {
            sol = orta + 1; // Sag tarafa git
        } else {
            sag = orta - 1; // Sol tarafa git
        }
    }
    return -1; // Bulunamadi
}