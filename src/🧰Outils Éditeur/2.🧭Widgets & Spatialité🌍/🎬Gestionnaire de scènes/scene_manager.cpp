#include "scene_manager.hpp"

#include "🧰Outils Éditeur/0.🧑‍💻Outils d'Édition et de Debug🪳/📰Journalisation/logger.hpp"

#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/callable_method_pointer.hpp>

using namespace godot;

namespace
{
const char32_t *SCENE_MANAGER_ICON = U"res://🖼️Editor Icons/🧭🌍/Scene Manager Icon.png";
}

#pragma region "Getter/Setter"
bool SceneManager::is_loading() const { return loading; }
float SceneManager::get_progress_percent() const { return progress_percent; }

Ref<PackedScene> SceneManager::get_scene_to_load() const { return scene_to_load; }
void SceneManager::set_scene_to_load(const Ref<PackedScene> &p_scene_to_load) { scene_to_load = p_scene_to_load; }

bool SceneManager::get_log_activated() const { return log_activated; }
void SceneManager::set_log_activated(bool p_activated) { log_activated = p_activated; }

Node *SceneManager::get_scene_root() const { return scene_root; }

void SceneManager::set_scene_root(Node *p_scene_root)
{
    if (p_scene_root == scene_root)
    {
        return;
    }

    // On Évite de définir un parent/ancêtre du SceneManager comme scene_root
    if (p_scene_root != nullptr && p_scene_root->is_ancestor_of(this))
    {
        _log(String(U"[color=red]⚠️ Le nouveau root de scène ne peut pas être un parent du gestionnaire de scènes ![/color] \n"
                    U"Déplacer le gestionnaire de scènes dans un autre node ou modifier le parent avant de changer le root."));
        return;
    }

    scene_root = p_scene_root;
}
#pragma endregion

void SceneManager::_log(const String &p_message) const
{
    if (log_activated)
    {
        log_it(p_message, this, SCENE_MANAGER_ICON);
    }
}
void SceneManager::_enter_tree() {}

void SceneManager::_exit_tree()
{
    if (scene_root != nullptr)
    {
        // Déconnecte l'ancien root du signal scene_changed
        const Callable on_scene_changed = callable_mp(this, &SceneManager::_on_scene_changed);
        if (scene_root->is_connected("scene_changed", on_scene_changed))
        {
            scene_root->disconnect("scene_changed", on_scene_changed);
        }
    }
}

void SceneManager::_ready()
{
    // _process ne tourne que pendant un chargement
    set_process(loading);
}

void SceneManager::load_scene_async()
{
    if (!scene_to_load.is_valid() || scene_to_load->get_path().is_empty())
    {
        _log(String(U"[color=red]⚠️ Aucune scène fournie pour le chargement ![/color]"));
        return;
    }

    if (scene_root == nullptr)
    {
        _log(String(U"[color=red]⚠️ Aucun scene_root défini pour instancier la scène ![/color]"));
        return;
    }

    // Un seul chargement à la fois
    if (loading)
    {
        _log(String(U"[color=yellow]⚠️ Chargement déjà en cours - Requête ignorée[/color]"));
        return;
    }

    // Requête de chargement en arrière-plan
    const Error error = ResourceLoader::get_singleton()->load_threaded_request(scene_to_load->get_path(), "PackedScene");
    if (error != OK)
    {
        _log(String(U"[color=red]❌ Erreur au démarrage du chargement de ") + scene_to_load->get_path() + " : " + itos(error) + "[/color]");
        return;
    }

    loading = true;
    progress_percent = 0.0f;
    set_process(true);
    emit_signal("loading_started");
    _log(String(U"[color=cyan]🚀 Chargement asynchrone démarré : ") + scene_to_load->get_path() + "[/color]");
}

void SceneManager::_process(double /*p_delta*/)
{
    if (!loading)
    {
        set_process(false);
        return;
    }

    // Reçoit la progression (0.0 à 1.0) : Array partagé par référence
    Array progress;
    ResourceLoader *loader = ResourceLoader::get_singleton();
    const ResourceLoader::ThreadLoadStatus status = loader->load_threaded_get_status(scene_to_load->get_path(), progress);

    switch (status)
    {
    case ResourceLoader::THREAD_LOAD_IN_PROGRESS:
    {
        progress_percent = progress.is_empty() ? 0.0f : (float)progress[0] * 100.0f;
        _log(String(U"[color=white]⏳ Progression : ") + String::num(progress_percent, 1) + "%[/color]");
        emit_signal("loading_progress", progress_percent);
        break;
    }
    case ResourceLoader::THREAD_LOAD_LOADED:
    {
        Ref<PackedScene> packed_scene = loader->load_threaded_get(scene_to_load->get_path());
        if (packed_scene.is_valid())
        {
            progress_percent = 100.0f;
            emit_signal("loading_progress", progress_percent);
            _log(String(U"[color=lime]✅ Chargement terminé ! Changement vers : ") + scene_to_load->get_path() + "[/color]");
            // Changement de scène après la frame courante, pour éviter les conflits d'état
            awaiting_scene_change = true;
            call_deferred("_replace_root_children_and_instantiate", packed_scene);
        }
        else
        {
            _log(String(U"[color=red]❌ La ressource chargée n'est pas une scène : ") + scene_to_load->get_path() + "[/color]");
        }
        _finish_loading();
        awaiting_scene_change = true;
        call_deferred("_replace_root_children_and_instantiate", packed_scene);
        break;
    }
    case ResourceLoader::THREAD_LOAD_FAILED:
        _log(String(U"[color=red]❌ Échec du chargement : ") + scene_to_load->get_path() + "[/color]");
        // Récupérer le résultat (nul) libère la tâche de chargement, sinon conservée jusqu'à la fermeture
        loader->load_threaded_get(scene_to_load->get_path());
        _finish_loading();
        break;
    case ResourceLoader::THREAD_LOAD_INVALID_RESOURCE:
        _log(String(U"[color=red]⚠️ Ressource invalide : ") + scene_to_load->get_path() + "[/color]");
        _finish_loading();
        break;
    }
}

void SceneManager::_replace_root_children_and_instantiate(const Ref<PackedScene> &p_packed_scene)
{
    if (!awaiting_scene_change)
    {
        return;
    }
    awaiting_scene_change = false;

    if (scene_root == nullptr || !p_packed_scene.is_valid())
    {
        return;
    }

    // Supprime tous les enfants du root de scène avant d'instancier la nouvelle scène
    const int child_count = scene_root->get_child_count();
    for (int i = 0; i < child_count; ++i)
    {
        Node *child = scene_root->get_child(i);
        if (child != nullptr)
        {
            child->queue_free();
        }
    }

    // Instancie la nouvelle scène et l'ajoute au root de scène
    Node *new_instance = p_packed_scene->instantiate();
    if (new_instance == nullptr)
    {
        _log(String(U"[color=red]❌ Impossible d'instancier la scène : ") + p_packed_scene->get_path() + "[/color]");
        return;
    }

    scene_root->add_child(new_instance);
    emit_signal("load_finished");
}

void SceneManager::_finish_loading()
{
    loading = false;
    set_process(false);
}

void SceneManager::_on_scene_changed()
{
    // Seuls les changements demandés par ce gestionnaire concluent un chargement
    if (!awaiting_scene_change)
    {
        return;
    }
    awaiting_scene_change = false;
    emit_signal("load_finished");
}

void SceneManager::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("load_scene_async"), &SceneManager::load_scene_async);
    ClassDB::bind_method(D_METHOD("is_loading"), &SceneManager::is_loading);
    ClassDB::bind_method(D_METHOD("get_progress_percent"), &SceneManager::get_progress_percent);
    ClassDB::bind_method(D_METHOD("get_log_activated"), &SceneManager::get_log_activated);
    ClassDB::bind_method(D_METHOD("set_log_activated", "activated"), &SceneManager::set_log_activated);
    ClassDB::bind_method(D_METHOD("get_scene_to_load"), &SceneManager::get_scene_to_load);
    ClassDB::bind_method(D_METHOD("set_scene_to_load", "scene_to_load"), &SceneManager::set_scene_to_load);
    ClassDB::bind_method(D_METHOD("get_scene_root"), &SceneManager::get_scene_root);
    ClassDB::bind_method(D_METHOD("set_scene_root", "scene_root"), &SceneManager::set_scene_root);
    ClassDB::bind_method(D_METHOD("_replace_root_children_and_instantiate", "packed_scene"), &SceneManager::_replace_root_children_and_instantiate);

    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "scene_root", PROPERTY_HINT_NODE_TYPE, "Node"), "set_scene_root", "get_scene_root");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "scene_to_load", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_scene_to_load", "get_scene_to_load");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "progress_percent", PROPERTY_HINT_RANGE, "0,100,0.1"), "", "get_progress_percent");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "log_activated"), "set_log_activated", "get_log_activated");

    ADD_SIGNAL(MethodInfo("loading_started"));
    ADD_SIGNAL(MethodInfo("loading_progress", PropertyInfo(Variant::FLOAT, "percent")));
    ADD_SIGNAL(MethodInfo("load_finished"));
}