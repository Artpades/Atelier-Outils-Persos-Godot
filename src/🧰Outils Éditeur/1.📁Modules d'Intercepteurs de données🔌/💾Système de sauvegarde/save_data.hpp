#ifndef SAVE_DATA_HPP
#define SAVE_DATA_HPP

#include "save_config.hpp"

#include "godot_cpp/variant/dictionary.hpp"
#include <godot_cpp/classes/resource.hpp>

namespace godot
{
// Une classe permettant de contenir une sauvegarde de donnée et de la manipuler pour y écrire et lire un fichier
class SaveData : public Resource
{
    GDCLASS(SaveData, Resource);

  private:
    /// L'identifiant du système de jeu : sert aussi de nom au fichier de sauvegarde.
    String system_id;
    /// Les données à sauvegarder (statistiques, état du monde, objets possédés, etc.).
    Dictionary data;
    /// Indique si les données de ce système doivent être chiffrées lors de l'écriture.
    bool is_encrypted = true;
    /// Clé de chiffrement AES-256 pour ce système. Doit faire exactement 32 caractères.
    String encryption_key = "REMPLACER_PAR_UNE_CLE_SECRETE_32";
    /// Chemins et extensions des fichiers de sauvegarde de ce système.
    Ref<SaveConfig> file_config;

  protected:
    static void _bind_methods();

  public:
    SaveData();

    // Getter / Setter

    String get_system_id() const;
    void set_system_id(const String &p_id);

    Dictionary get_data() const;
    void set_data(const Dictionary &p_data);

    bool get_is_encrypted() const;
    void set_is_encrypted(bool p_encrypted);

    String get_encryption_key() const;
    void set_encryption_key(const String &p_key);

    Ref<SaveConfig> get_file_config() const;
    void set_file_config(const Ref<SaveConfig> &p_config);
};
} // namespace godot

#endif