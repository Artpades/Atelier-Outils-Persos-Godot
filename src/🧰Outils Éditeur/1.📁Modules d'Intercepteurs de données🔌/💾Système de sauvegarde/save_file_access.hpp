#ifndef SAVE_FILE_ACCESS_HPP
#define SAVE_FILE_ACCESS_HPP

#include "save_config.hpp"
#include "save_data.hpp"

#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>

namespace godot
{
// SaveFileAccess permet de lire, écrire et supprimer des fichiers de sauvegarde sur disque, avec chiffrement du protocole AES-256 CBC optionnel.
// Les données passent par SaveSerializer (soit la classe qui convertit des données typés en fichier JSON).
// Avec cette classe, le fichier créé se nomme `<save_directory><system_id><extension>`, l'extension dépendant du chiffrement.
class SaveFileAccess : public Object
{
    GDCLASS(SaveFileAccess, Object)

  private:
    static PackedByteArray pad_key(const String &p_key);
    static PackedByteArray generate_iv(const String &p_key);
    static PackedByteArray encrypt(const PackedByteArray &p_data, const String &p_key);
    static PackedByteArray decrypt(const PackedByteArray &p_data, const String &p_key);

    static String get_path(const String &p_system_id, bool p_encrypted, const Ref<SaveConfig> &p_config);
    static void ensure_directory_exists(const Ref<SaveConfig> &p_config);

  protected:
    static void _bind_methods();

  public:
    static Error write(const Ref<SaveData> &p_save_data, const Ref<SaveConfig> &p_config);
    static Ref<SaveData> read(const String &p_system_id, const Ref<SaveConfig> &p_config, bool p_encrypted = false, const String &p_encryption_key = String());
    static void delete_file(const String &p_system_id, const Ref<SaveConfig> &p_config, bool p_encrypted = false);
};
} // namespace godot

#endif // SAVE_FILE_ACCESS_HPP