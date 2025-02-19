/*
                                \\_V_//
                                \/=|=\/
                                 [=v=]
                               __\___/_____
                              /..[  _____  ]
                             /_  [ [  M /] ]
                            /../.[ [ M /@] ]
                           <-->[_[ [M /@/] ]
                          /../ [.[ [ /@/ ] ]
     _________________]\ /__/  [_[ [/@/ C] ]
    <_________________>>0---]  [=\ \@/ C / /
       ___      ___   ]/000o   /__\ \ C / /
          \    /              /....\ \_/ /
       ....\||/....           [___/=\___/
      .    .  .    .          [...] [...]
     .      ..      .         [___/ \___]
     .    0 .. 0    .         <---> <--->
  /\/\.    .  .    ./\/\      [..]   [..]
 / / / .../|  |\... \ \ \    _[__]   [__]_
/ / /       \/       \ \ \  [____>   <____]
*/

#ifndef GAMEHISTORY_H_
#define GAMEHISTORY_H_

/*  _   _ _     _             _                        _ _                   */
/* | | | (_)___| |_ ___  _ __(_) __ _ _   _  ___    __| ( )_   _ _ __   ___  */
/* | |_| | / __| __/ _ \| '__| |/ _` | | | |/ _ \  / _` |/| | | | '_ \ / _ \ */
/* |  _  | \__ \ || (_) | |  | | (_| | |_| |  __/ | (_| | | |_| | | | |  __/ */
/* |_| |_|_|___/\__\___/|_|  |_|\__, |\__,_|\___|  \__,_|  \__,_|_| |_|\___| */
/*  _ __   __ _ _ __| |_(_) ___    |_|                                       */
/* | '_ \ / _` | '__| __| |/ _ \                                             */
/* | |_) | (_| | |  | |_| |  __/                                             */
/* | .__/ \__,_|_|   \__|_|\___|                                             */
/* |_|                                                                       */

/**************************************************/
/*+ Type utilisé pour une entrée de l'historique +*/
/**************************************************/

typedef struct turn_s {
  int i;
  int j;
  int move;
} turn;

/***************************/
/*+ L'historique lui-même +*/
/***************************/

/**
 * @brief
 * Le type utilisé pour représenter l'historique (la vraie définition est à
 * compléter dans le fichier .c)
 */
typedef struct history history;

/**
 * @brief
 * Création d'un historique vide.
 *
 * @return
 * L'historique créé.
 */
history *create_history(void);

/**
 * @brief
 * Libération de tout l'historique.
 */
void free_history(history * //< L'historique.
);

/**
 * @brief Insertion d'une nouvelle entrée dans l'historique.
 *
 * @details
 * C'est cette fonction qui est utilisée pour enregistrer une action effectuée
 * par le joueur dans l'historique. Elle devra supprimer TOUTES les entrées de
 * tours futurs. Après l'application de cette fonction:
 * - Il n'y a plus de tours futurs.
 * - Le tour passé le plus récent correspond à l'entrée qu'on vient d'ajouter.
 * - Les tours passés qui étaient déjà présents ont été décalés d'un cran dans
 *   le passé.
 *
 * @attention
 * L'entrée à ajouter n'est pas passée par un pointeur.
 */
void add_entry_history(turn //< L'entrée à ajouter (on remarquera que ce
                            // paramètre n'est PAS un pointeur).
                       ,
                       history * //< L'historique à modifier.
);

/**
 * @brief Calcule le nombre d'entrées futures dans l'historique.
 *
 * @return Le nombre d'entrées futures.
 */
int sizenext_history(history * //!< L'historique.
);

/**
 * @brief Calcule le nombre d'entrées passées dans l'historique.
 *
 * @return Le nombre d'entrées passées.
 */
int sizeprev_history(history * //!< L'historique.
);

/**
 * @brief Remonte l'historique d'un tour (si il y a des entrées passés).
 */
void rewind_history(history * //< L'historique.
);

/**
 * @brief Avance l'historique d'un tour (si il y a des entrée futures).
 */
void continue_history(history * //< L'historique.
);

/**
 * @brief
 * Récupération du plus récent des tours passés (si il y en a un).
 *
 * @return
 * Pointeur vers l'entrée du plus récent des tours passés (NULL si il n'y en a
 * pas).
 *
 * @remark
 * On ne demande pas ici de créér une copie de l'entrée. Il faut simplement
 * retourner un pointeur vers l'endroit où cette entrée est stockée dans
 * l'historique.
 */
turn *last_move_history(history * //!< L'historique.
);

/**
 * @brief
 * Récupération du plus proche des tours futurs (si il y en a un).
 *
 * @return
 * Pointeur vers l'entrée du plus proche des tours futurs (NULL si il n'y en a
 * pas).
 *
 * @remark
 * On ne demande pas ici de créér une copie de l'entrée. Il faut simplement
 * retourner un pointeur vers l'endroit où cette entrée est stockée dans
 * l'historique.
 */
turn *next_move_history(history * //!< L'historique.
);

/**
 * @brief
 * Restauration d'une histoire
 *
 * @return
 * Une nouvelle histoire restaurée
 */
history *reset_history(history * //!< L'historique.
);
#endif
