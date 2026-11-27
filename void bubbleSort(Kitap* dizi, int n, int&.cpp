void bubbleSort(Kitap* dizi, int n, int& karsilastirma, int& takas) {
    karsilastirma = 0;
    takas = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            karsilastirma++; // Her if kontrolu bir karsilastirmadir
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                // Yer degistir (Takas / Swap)
                Kitap temp = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = temp;
                takas++;
            }
        }
    }
}