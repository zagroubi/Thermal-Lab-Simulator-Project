
# Isıl Deneyler Laboratuvarı Simülatörü

Bu proje, sekiz farklı malzemenin ısıl özelliklerini kullanarak dokuz temel ısı ve sıcaklık deneyini gerçekleştiren C diliyle yazılmış bir konsol uygulamasıdır.

## Derleme ve çalıştırma

Linux veya Kali Linux üzerinde proje ana klasöründeyken:

```bash
gcc -std=c11 -Wall -Wextra -pedantic src/main.c -lm -o isil_deneyler
./isil_deneyler
```

## Program özellikleri

- 0–9 arasında seçim yapılabilen menü.
- Dokuz ayrı deney hesaplaması.
- Dizi elemanlarına pointer aritmetiğiyle erişim.
- Deney sonuçları için dinamik bellek ayırma ve işlem sonunda belleği serbest bırakma.
- Sayısal girişlerin ve menü seçimlerinin doğrulanması.
- En yüksek ve en düşük sonuçların ortak bir fonksiyonla bulunması.
- Eşit sonuçlarda daha küçük indeksin korunması.

## Deneyler

1. Isı miktarı
2. Sıcaklık değişimi
3. Kütle hesaplama
4. Isı sığası
5. Boyca genleşme
6. Hacimce genleşme
7. Isı iletimi
8. Isıtma süresi
9. Isıl denge (kalorimetre)

## Malzemeler

Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam.


