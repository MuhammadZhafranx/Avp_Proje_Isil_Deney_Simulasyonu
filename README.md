# Malzeme Laboratuvarı Isıl Deney Simülasyon Sistemi

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü **Algoritmalar ve Programlama** dersi 2026-2027 Güz Dönemi proje ödevidir.

## Özellikler
- 8 farklı mühendislik malzemesi (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) için 9 temel ısıl deney simülasyonu.
- `struct` kullanılmadan paralel diziler ve tamamen **pointer aritmetiği** (`*(ptr + i)`) ile veri erişimi.
- Her deney fonksiyonunda `malloc` ve `free` ile dinamik bellek yönetimi.
- Ternary operatör (`?:`) ile negatif girdi dönüşümü ve sıfıra bölme koruması.

## Derleme ve Çalıştırma
```bash
gcc avp_proje26.c -o deney_simulasyonu
./deney_simulasyonu
```
