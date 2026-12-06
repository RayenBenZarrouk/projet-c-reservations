#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SALLES 5
#define MAX_RESERVATIONS 100

typedef struct {
    char nom[30];
    int capacite;
    float tarif_horaire;
    char equipements[50];
} Salle;

typedef struct {
    int id;
    char nom_client[50];
    char salle[30];
    char date[15];
    int heure_debut;
    int heure_fin;
    int nombre_personnes;
    float tarif;
    char statut[20];
} Reservation;

Salle salles[MAX_SALLES];
int nb_salles = 3;

Reservation reservations[MAX_RESERVATIONS];
int nb_reservations = 0;

void sauvegarder_tarifs() {
    FILE *f = fopen("config_tarifs.txt", "w");
    if (f == NULL) return;
    for (int i = 0; i < nb_salles; i++) {
        fprintf(f, "%s %d %.2f %s\n", salles[i].nom, salles[i].capacite,
                salles[i].tarif_horaire, salles[i].equipements);
    }
    fclose(f);
}

void charger_tarifs() {
    FILE *f = fopen("config_tarifs.txt", "r");
    if (f == NULL) {
        strcpy(salles[0].nom, "Salle_A");
        salles[0].capacite = 10;
        salles[0].tarif_horaire = 50.0;
        strcpy(salles[0].equipements, "Projecteur_Wifi");

        strcpy(salles[1].nom, "Salle_B");
        salles[1].capacite = 25;
        salles[1].tarif_horaire = 90.0;
        strcpy(salles[1].equipements, "Ecran_Visio_Wifi");

        strcpy(salles[2].nom, "Salle_C");
        salles[2].capacite = 50;
        salles[2].tarif_horaire = 150.0;
        strcpy(salles[2].equipements, "Sono_Clim_Projecteur");

        sauvegarder_tarifs();
    } else {
        nb_salles = 0;
        while (fscanf(f, "%s %d %f %s", salles[nb_salles].nom, &salles[nb_salles].capacite,
                      &salles[nb_salles].tarif_horaire, salles[nb_salles].equipements) == 4) {
            nb_salles++;
        }
        fclose(f);
    }
}

void sauvegarder_reservations() {
    FILE *f = fopen("reservations.txt", "w");
    if (f == NULL) return;
    for (int i = 0; i < nb_reservations; i++) {
        fprintf(f, "%d %s %s %s %d %d %d %.2f %s\n",
                reservations[i].id, reservations[i].nom_client,
                reservations[i].salle, reservations[i].date,
                reservations[i].heure_debut, reservations[i].heure_fin,
                reservations[i].nombre_personnes, reservations[i].tarif,
                reservations[i].statut);
    }
    fclose(f);
}

void charger_reservations() {
    FILE *f = fopen("reservations.txt", "r");
    if (f == NULL) return;
    nb_reservations = 0;
    while (fscanf(f, "%d %s %s %s %d %d %d %f %s",
                  &reservations[nb_reservations].id, reservations[nb_reservations].nom_client,
                  reservations[nb_reservations].salle, reservations[nb_reservations].date,
                  &reservations[nb_reservations].heure_debut, &reservations[nb_reservations].heure_fin,
                  &reservations[nb_reservations].nombre_personnes, &reservations[nb_reservations].tarif,
                  reservations[nb_reservations].statut) == 9) {
        nb_reservations++;
    }
    fclose(f);
}

void generer_facture(Reservation r) {
    char nom_fichier[40];
    sprintf(nom_fichier, "facture_%d.txt", r.id);

    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) return;

    int duree = r.heure_fin - r.heure_debut;
    fprintf(f, " FACTURE N°%d \n", r.id);
    fprintf(f, "Client  : %s\n", r.nom_client);
    fprintf(f, "Salle   : %s\n", r.salle);
    fprintf(f, "Date    : %s\n", r.date);
    fprintf(f, "Duree   : %d heure(s)\n", duree);
    fprintf(f, "Montant : %.2f DT\n", r.tarif);
    fprintf(f, "\n");
    fclose(f);

    printf("Facture sauvegardee dans le fichier : %s\n", nom_fichier);
}

int trouver_salle(char *nom) {
    for (int i = 0; i < nb_salles; i++) {
        if (strcmp(salles[i].nom, nom) == 0) return i;
    }
    return -1;
}

int verifier_capacite(int idx_salle, int nb_personnes) {
    return (nb_personnes <= salles[idx_salle].capacite);
}

int verifier_disponibilite(char *salle, char *date, int debut, int fin) {
    for (int i = 0; i < nb_reservations; i++) {
        if (strcmp(reservations[i].statut, "Confirmee") == 0 &&
            strcmp(reservations[i].salle, salle) == 0 &&
            strcmp(reservations[i].date, date) == 0) {
            if (debut < reservations[i].heure_fin && fin > reservations[i].heure_debut) {
                return 0;
            }
        }
    }
    return 1;
}

float calculer_tarif(int idx_salle, int debut, int fin) {
    int duree = fin - debut;
    return salles[idx_salle].tarif_horaire * duree;
}

void creer_reservation() {
    Reservation r;
    printf("\n--- Nouvelle Reservation ---\n");
    for (int i = 0; i < nb_salles; i++) {
        printf("* %s | Capacite: %d | Tarif: %.2f DT/h | Equipements: %s\n",
               salles[i].nom, salles[i].capacite, salles[i].tarif_horaire, salles[i].equipements);
    }

    printf("\nNom du client (sans espaces) : ");
    scanf("%s", r.nom_client);
    printf("Nom de la salle : ");
    scanf("%s", r.salle);

    int idx = trouver_salle(r.salle);
    if (idx == -1) {
        printf("Erreur : Salle inexistante.\n");
        return;
    }

    printf("Nombre de personnes : ");
    scanf("%d", &r.nombre_personnes);
    if (!verifier_capacite(idx, r.nombre_personnes)) {
        printf("Erreur : Capacite insuffisante (Max = %d).\n", salles[idx].capacite);
        return;
    }

    printf("Date (JJ/MM/AAAA) : ");
    scanf("%s", r.date);
    printf("Heure de debut (0-23) : ");
    scanf("%d", &r.heure_debut);
    printf("Heure de fin (1-24) : ");
    scanf("%d", &r.heure_fin);

    if (r.heure_fin <= r.heure_debut) {
        printf("Erreur : Heure de fin invalide.\n");
        return;
    }

    if (!verifier_disponibilite(r.salle, r.date, r.heure_debut, r.heure_fin)) {
        printf("Erreur : Conflit horaire, la salle est deja reservee.\n");
        return;
    }

    r.id = nb_reservations + 1;
    r.tarif = calculer_tarif(idx, r.heure_debut, r.heure_fin);
    strcpy(r.statut, "Confirmee");

    reservations[nb_reservations++] = r;
    sauvegarder_reservations();

    printf("Reservation confirmee ! Cout total = %.2f DT\n", r.tarif);
    generer_facture(r);
}

void afficher_statistiques() {
    printf("\n--- Module de Statistiques ---\n");
    int max_res = -1;
    char plus_populaire[30] = "Aucune";

    for (int i = 0; i < nb_salles; i++) {
        float ca = 0;
        int count = 0;
        for (int j = 0; j < nb_reservations; j++) {
            if (strcmp(reservations[j].statut, "Confirmee") == 0 &&
                strcmp(reservations[j].salle, salles[i].nom) == 0) {
                ca += reservations[j].tarif;
                count++;
            }
        }
        printf("Salle %s : %d reservation(s) | Chiffre d'affaires = %.2f DT\n",
               salles[i].nom, count, ca);

        if (count > max_res) {
            max_res = count;
            strcpy(plus_populaire, salles[i].nom);
        }
    }
    printf("-> Salle la plus populaire : %s (%d reservations)\n", plus_populaire, max_res);

    int res_par_mois[13] = {0};
    for (int j = 0; j < nb_reservations; j++) {
        if (strcmp(reservations[j].statut, "Confirmee") == 0) {
            int jj, mm, aaaa;
            if (sscanf(reservations[j].date, "%d/%d/%d", &jj, &mm, &aaaa) == 3) {
                if (mm >= 1 && mm <= 12) res_par_mois[mm]++;
            }
        }
    }
    printf("\nNombre de reservations par mois :\n");
    for (int m = 1; m <= 12; m++) {
        if (res_par_mois[m] > 0) {
            printf("Mois %02d : %d reservation(s)\n", m, res_par_mois[m]);
        }
    }
}

void annuler_reservation() {
    int id;
    printf("\nEntrez l'ID de la reservation a annuler : ");
    scanf("%d", &id);

    for (int i = 0; i < nb_reservations; i++) {
        if (reservations[i].id == id && strcmp(reservations[i].statut, "Confirmee") == 0) {
            strcpy(reservations[i].statut, "Annulee");
            sauvegarder_reservations();
            printf("Reservation N°%d annulee avec succes.\n", id);
            return;
        }
    }
    printf("Reservation introuvable ou deja annulee.\n");
}

void afficher_reservations() {
    printf("\n--- Liste des Reservations ---\n");
    for (int i = 0; i < nb_reservations; i++) {
        printf("ID:%d | Client:%s | Salle:%s | Date:%s (%dh-%dh) | %d pers | %.2f DT | Statut:%s\n",
               reservations[i].id, reservations[i].nom_client, reservations[i].salle,
               reservations[i].date, reservations[i].heure_debut, reservations[i].heure_fin,
               reservations[i].nombre_personnes, reservations[i].tarif, reservations[i].statut);
    }
}

int main() {
    charger_tarifs();
    charger_reservations();

    int choix;
    do {
        printf("\nSYSTEME DE GESTION DE RESERVATIONS \n");
        printf("1. Creer une reservation \n");
        printf("2. Afficher les reservations\n");
        printf("3. Afficher les statistiques \n");
        printf("4. Annuler une reservation \n");
        printf("0. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: creer_reservation(); break;
            case 2: afficher_reservations(); break;
            case 3: afficher_statistiques(); break;
            case 4: annuler_reservation(); break;
            case 0: printf("Fin du programme.\n"); break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);

    return 0;
}
