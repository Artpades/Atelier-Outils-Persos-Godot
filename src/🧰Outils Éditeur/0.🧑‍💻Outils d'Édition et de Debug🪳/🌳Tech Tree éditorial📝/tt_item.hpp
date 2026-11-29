// Tech Tree Item : est la classe qui permet de créer un item qui pourront se lier entre eux et faire réagir
#ifndef TT_ITEM_HPP
#define TT_ITEM_HPP

#include <godot_cpp/classes/panel_container.hpp>
#include <godot_cpp/variant/array.hpp>
namespace godot
{

// Les TTNodes représentes les nœuds d'extrémités de chaque item permettant de connecter
// deux items entre eux sous conditions et avec réactions.
struct TTNode
{
};
// Une classe qui permet de créer des Controls qui pourront se lier entre eux et faire réagir.
class TTItem : public PanelContainer
{
    GDCLASS(TTItem, PanelContainer)

  private:
    // Tableau de noeuds entrants
    // Tableau de noeuds sortants
  protected:
    static void _bind_method();

  public:
    // Méthode de connection d'un noeud à l'autre
    bool try_connect(const String &p_node_name);
};
} // namespace godot

#endif