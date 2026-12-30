#include <stdio.h>
#include <string.h>
#include "community.h"
#include "fast_greedy.h"

void FastGreedyCommunityDetection(struct Graph* graph){
    int V = graph -> vertices ;

    int current_communities[V] ; // Üzerinden çalışılan topluluk dizisi
    int best_communities[V] ;    // Bulacağımız en iyi topluluk dizisi

    for(int i = 0 ; i < V ; i++){
        current_communities[i] = i ;
        best_communities[i] = i ;
        // Başlangıçta herkes kendi tek kişilik grubundadır.
    }

    double max_modularity = - 1.0 ; // Başlangıçtaki en iyi modülerlik değeri
    int best_step_index = 0  ;      // Hangi adımda en iyi sonucu alıyoruz ?

    // Birleştirme Adımları
    for(int step = 0 ; step < V -1 ; step++){
        double best_Q = -999.0 ;   //Bu adımda bulduğumuz en iyi değer
        int merge_source_id = -1 ; //Birleştirilecek kaynak düğüm
        int merge_target_id = -1 ; //Bİrleştirilecek hedef düğüm

        for(int i = 0 ; i < V ; i++){
            for(int j = 0 ; j < V ; j++){
                if (current_communities[i] == current_communities[j])
                    continue; //Aynı toplulukta ise geç

                int group1 = current_communities[i];
                int group2 = current_communities[j];

                // Geçici bir dizi oluştur ve birleştirmeyi uygula
                int temp_communities[V];
                // Mevcut durumu kopyala
                memcpy(temp_communities, current_communities, V * sizeof(int));

                // Grupları birleştirme
                for (int k = 0; k < V; k++) {
                    if (temp_communities[k] == group2) {
                        temp_communities[k] = group1;
                    }
                }

                double current_Q = CalculateModularity(graph,temp_communities) ;

                // En iyi değer ise güncelle
                if(current_Q > best_Q){
                    best_Q = current_Q;
                    merge_source_id = group2;
                    merge_target_id = group1;
            }
        }
    }

    // Denemeyi gerçek diziye uygula ve birleştir
    if (merge_source_id != -1) {
            for (int k = 0; k < V; k++) {
                if (current_communities[k] == merge_source_id) {
                    current_communities[k] = merge_target_id;
                }
            }
        }

    printf("Adim %d: Grup %d ve Grup %d birlesti. Yeni Q: %f\n",step + 1, merge_source_id, merge_target_id, best_Q) ;

    if (best_Q > max_modularity){
            max_modularity = best_Q ;
            best_step_index = step + 1 ;
            // En iyi yapıyı kopyala
            memcpy(best_communities, current_communities, V * sizeof(int)) ;
        }
    }

    printf("\n--- FastGreedy Sonuc ---\n") ;
    printf("En yuksek Modularity (Q): %f (Adim %d)\n", max_modularity, best_step_index) ;
    printf("Bulunan Topluluk Yapisi:\n") ;
   
    printGroupedCommunities(best_communities, V);
}
