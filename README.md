# 🏢 Système de Gestion de Réservations de Salles

**Projet de Programmation C Avancée (2025 - 2026)**  
**École Nationale des Sciences de l'Informatique (ENSI)**

### 👥 Réalisé par :
* **Rayen Ben Zarrouk**
* **Rayen Zoghlami**

---

## 📋 Description du Projet
Application console développée en langage C permettant de gérer la réservation de salles de réunion pour entreprises et espaces de coworking, avec vérification automatique des conflits horaires, facturation automatique, statistiques et sauvegarde persistante des données.

---

## ⚙️ Fonctionnalités Réalisées (Tâches)

| Tâche | Description | Implémentation dans le code |
| :--- | :--- | :--- |
| **Tâche 1** | Modèle de données | Structures `Salle` et `Reservation` complètes |
| **Tâche 2** | Système de réservation | Vérification de disponibilité, capacité, conflits horaires et calcul du coût (`creer_reservation`) |
| **Tâche 3** | Gestion des tarifs | Tarifs différents par salle sauvegardés dans `config_tarifs.txt` |
| **Tâche 4** | Génération de factures | Création automatique d'un fichier dédié `facture_<id>.txt` après chaque réservation |
| **Tâche 5** | Module de statistiques | Calcul du chiffre d'affaires par salle, salle la plus populaire et réservations par mois |
| **Tâche 6** | Persistance des données | Chargement au démarrage et sauvegarde automatique dans `reservations.txt` |
| **Tâche ajoutée** | Annulation de réservation | Possibilité d'annuler une réservation (`annuler_reservation`) pour libérer le créneau horaire |

---

## 📁 Structure des Fichiers
* `main.c` : Code source complet de l'application.
* `config_tarifs.txt` : Fichier de configuration contenant les salles, capacités, tarifs horaires et équipements (généré automatiquement).
* `reservations.txt` : Base de données textuelle enregistrant toutes les réservations.
* `facture_X.txt` : Factures individuelles générées automatiquement pour chaque réservation confirmée.

---

## 🚀 Compilation et Exécution

Pour compiler et exécuter le programme avec **GCC** :

```bash
gcc main.c -o gestion_reservations
./gestion_reservations
