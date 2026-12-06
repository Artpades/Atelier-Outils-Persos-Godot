#ifndef SAVE_MANAGER_HPP
#define SAVE_MANAGER_HPP

#include "save_config.hpp"
#include "save_data.hpp"

#include <godot_cpp/classes/object.hpp>

namespace godot
{
class SaveManager : public Object
{
    GDCLASS(SaveManager, Object);

  protected:
    static void _bind_methods();

  public:
    static void save(const Ref<SaveData> &p_save_data, const Ref<SaveConfig> &p_config);
    static Ref<SaveData> load(const Ref<SaveData> &p_save_data, const Ref<SaveConfig> &p_config);
    static void delete_save(const Ref<SaveData> &p_save_data, const Ref<SaveConfig> &p_config);
};
} // namespace godot
#endif