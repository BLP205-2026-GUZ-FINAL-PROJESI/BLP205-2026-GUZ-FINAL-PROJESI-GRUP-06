void insertionSort(Kitap* dizi, int n, int& karsilastirma, int& kaydirma) {
    karsilastirma = 0;
    kaydirma = 0;

    for (int i = 1; i < n; i++) {
        Kitap anahtar = dizi[i]; // Eline aldigin kitap
        int j = i - 1;

        while (j >= 0) {
            karsilastirma++; // Karsilastirma yapiliyor
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j]; // Bir saga kaydir
                kaydirma++;
                j--;
            } else {
                break; // Dogru yeri bulduk, donguden cik
            }
        }
        dizi[j + 1] = anahtar; // Kitabi bosluga yerlestir
    }
}