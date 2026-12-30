# Karate Kulübünde Topluluk Tespiti

[English](README.md) | **Türkçe**

C ile sıfırdan yazılmış dört topluluk tespiti algoritmasının Zachary Karate Kulübü ağı (34 üye, 78 arkadaşlık) üzerinde karşılaştırması. İkisi bilinen yöntemler: Fast Greedy ve Louvain. Diğer ikisini, Friendship ve Popularity'yi, ben geliştirdim.

Projeyi Veri Yapıları ve Algoritmalar dersi için yazdım. Yalnızca standart C kütüphanesini kullanıyor.

## Sonuçlar

Algoritmalar modularity (Q) değeriyle karşılaştırılıyor. Q, topluluk içindeki bağlantıların rastgele bir ağda beklenenden ne kadar yoğun olduğunu ölçer. Yüksek olması daha iyidir.

| Algoritma | Q | Topluluk sayısı |
|---|---|---|
| Louvain | 0.4188 | 4 |
| **Popularity** (özgün) | 0.4156 | 4 |
| Fast Greedy | 0.3807 | 3 |
| **Friendship** (özgün) | 0.3672 | 5 |

Popularity bu ağda Fast Greedy'den yüksek bir değer alıyor ve Louvain'e yaklaşıyor. Karşılaştırma tek ve küçük bir graf üzerinde yapıldığı için sıralama başka ağlarda değişebilir.

Louvain'in bulduğu topluluklar:

```
[ 1 2 3 4 8 10 12 13 14 18 20 22 ]
[ 5 6 7 11 17 ]
[ 9 15 16 19 21 23 27 30 31 33 34 ]
[ 24 25 26 28 29 32 ]
```

## Algoritmalar

### Fast Greedy
Başlangıçta her düğüm kendi topluluğundadır. Her adımda, birleştiğinde en yüksek Q değerini veren iki topluluk birleştirilir. Yol boyunca görülen en iyi bölünme saklanır.

### Louvain
1. Her düğüm, Q'yu en çok artıran komşu topluluğa geçer. Bu, hiçbir geçiş Q'yu artırmayana kadar sürer.
2. Her topluluk tek bir süper düğüme dönüştürülür ve işlem küçülen graf üzerinde tekrarlanır.

Bu ağda graf 34 düğümden 6'ya, sonra 4'e iniyor. Son topluluklar orijinal üyelere geri eşleniyor.

### Friendship (Arkadaşlık)
Her kenara, iki kişinin arkadaş çevresinin ne kadar örtüştüğüne göre puan verir:

```
puan = (ortak komşu + 1) / min(derece(u), derece(v))
```

Her adımda en yüksek puanlı kenarın bağladığı iki topluluk birleştirilir. Eşitlikte toplam derecesi büyük olan çift seçilir. En iyi Q değerini veren bölünme saklanır.

### Popularity (Popülerlik)
Her kenara bir kez puan verir ve kenarları büyükten küçüğe sıralar:

```
öncelik = 1000 * (ortak komşu + 1) / (derece(u) + derece(v) + 1)
```

Kenarlar bu sırayla işlenir ve birleştirme yalnızca Q'yu artırıyorsa kabul edilir. Derece toplamına bölmek, çok bağlantılı üyelerin baskın çıkmasını önler. Böylece ortak çevresi güçlü kenarlar öne geçer.

## Derleme ve çalıştırma

Program `data/graph_data.txt` dosyasını göreli yoldan okuduğu için komutları projenin ana klasöründe çalıştırın.

```sh
gcc -Iinclude src/*.c -o karate
./karate
```

Windows'ta `.\karate.exe` ile çalıştırın. `make` kuruluysa `make` ile de derleyebilirsiniz.

## Proje yapısı

```
├── data/graph_data.txt   kenar listesi, her satırda bir "u v" çifti
├── include/              başlık dosyaları
└── src/
    ├── main.c            dört algoritmayı çalıştırır
    ├── graph.c           komşuluk listesi ve dosya okuma
    ├── community.c       modularity ve toplulukları yazdırma
    ├── fast_greedy.c
    ├── louvain.c
    ├── friendship.c
    └── popularity.c
```

## Veri kümesi

W. W. Zachary, "An Information Flow Model for Conflict and Fission in Small Groups," *Journal of Anthropological Research*, 33(4), 452–473, 1977.

## Yazar

Arda Bayrak
