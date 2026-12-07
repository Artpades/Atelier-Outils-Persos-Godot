#ifndef SCENE_MANAGER_HPP
#define SCENE_MANAGER_HPP

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/core/object_id.hpp>

namespace godot
{
// SceneManager est un gestionnaire permettant de charger des scènes de manière asynchrone, avec suivi de progression et journalisation optionnelle.
class SceneManager : public Node
{
    GDCLASS(SceneManager, Node)
  private:
    // Racine du monde où la scène sera instanciée/modifiée.
    // En outre, il doit un prendre un Node qui représente le monde (par exemple, qui s'appelle World), ce qui va faire que ça modifier ses enfants et les
    // ce qui permet de ne pas interférer avec les autres scènes (par exemple, l'UI, les constances (Joueur, Score), ou le gestionnaire dans l'arborescence).
    Node *scene_root = nullptr;
    // Scène à changer à la demande
    Ref<PackedScene> scene_to_load;
    // Flag indiquant qu'un chargement de scène est en cours
    bool loading = false;
    // Si True, le gestionnaire journalise les événements de chargement dans la console.
    bool awaiting_scene_change = false;
    // Progression du chargement en cours, de 0 à 100.
    float progress_percent = 0.0f;
    // Si True, le gestionnaire journalise les événements de chargement dans la console.
    bool log_activated = false;

    // Termine le chargement en cours, réinitialise les flags et arrête le process.
    void _finish_loading();
    // Callback appelé à chaque changement de scène effectif, pour notifier les abonnés et réinitialiser le flag awaiting_scene_change.
    void _on_scene_changed();
    // Journalise un message dans la console si log_activated est True.
    void _log(const String &p_message) const;

    void _replace_root_children_and_instantiate(const Ref<PackedScene> &p_packed_scene);

  protected:
    static void _bind_methods();

  public:
    void _enter_tree() override;
    void _exit_tree() override;
    void _ready() override;
    void _process(double p_delta) override;

    // Exécute le chargement asynchrone d'une scène, avec suivi de progression et journalisation optionnelle.
    void load_scene_async();

    // Retourne True si un chargement de scène est en cours.
    bool is_loading() const;

    Ref<PackedScene> get_scene_to_load() const;
    void set_scene_to_load(const Ref<PackedScene> &p_scene_to_load);
    // Retourne la progression du chargement en cours, de 0 à 100. Si aucun chargement n'est en cours, retourne 0.
    float get_progress_percent() const;

    bool get_log_activated() const;
    void set_log_activated(bool p_activated);

    Node *get_scene_root() const;
    void set_scene_root(Node *p_scene_root);
};
} // namespace godot

#endif // SCENE_MANAGER_HPP