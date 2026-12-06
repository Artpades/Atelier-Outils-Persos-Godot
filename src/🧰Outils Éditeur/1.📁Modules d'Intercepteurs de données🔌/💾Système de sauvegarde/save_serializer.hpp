#ifndef SAVE_SERIALIZER_HPP
#define SAVE_SERIALIZER_HPP

#include "save_data.hpp"

#include <godot_cpp/classes/object.hpp>

namespace godot
{
// SaveSerializer est une classe qui permet de convertir des données typés dans Godot dans des fichiers de sauvegarde
// Cette classe sera utiliser pour la classe SaveFileAccess qui permet lire
// Son rôle sera de convertir donner le format JSON en texte pour que SaveFileAccess puisse rédiger (et chiffrer accessoirement) dans un fichier
class SaveSerializer : public Object
{
    GDCLASS(SaveSerializer, Object)

  protected:
    static void _bind_methods();

  public:
    // Permet de convertir le nom et ses données d'un SaveData en format JSON sur une ligne, soit { "system_id": ..., "data": ... }.
    // Les types non JSON (Vector2, Color...) deviennent du texte.
    static String serialize(const Ref<SaveData> &p_save_data);
    // Permet de construire et renvoyer un SaveData à partir d'un texte en format JSON
    // Est utilisée pour le chargement de sauvegarde
    static Ref<SaveData> deserialize(const String &p_json);
};
} // namespace godot

#endif // SAVE_SERIALIZER_HPP