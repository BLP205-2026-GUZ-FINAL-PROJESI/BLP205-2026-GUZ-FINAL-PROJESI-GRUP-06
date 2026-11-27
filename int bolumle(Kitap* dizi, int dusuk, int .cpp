int bolumle(Kitap* dizi, int dusuk, int yuksek, int& karsilastirma, int& takas) {
    int pivot = dizi[yuksek].id; // En sondaki elemani pivot sec
    int i = dusuk - 1;

    for (int j = dusuk; j < yuksek; j++) {
        karsilastirma++;
        if (dizi[j].id < pivot) {
            i++;
            Kitap temp = dizi[i];
            dizi[i] = dizi[j];
            dizi[j] = temp;
            takas++;
        }
    }

    // Pivotu dogru yerine koy
    Kitap temp = dizi[i + 1];
    dizi[i + 1] = dizi[yuksek];
    dizi[yuksek] = temp;
    takas++;

    return i + 1;
}

void quickSort(Kitap* dizi, int dusuk, int yuksek, int& karsilastirma, int& takas) {
    if (dusuk < yuksek) {
        int pi = bolumle(dizi, dusuk, yuksek, karsilastirma, takas);
        quickSort(dizi, dusuk, pi - 1, karsilastirma, takas);  // Sol taraf
        quickSort(dizi, pi + 1, yuksek, karsilastirma, takas); // Sag taraf
    }
}