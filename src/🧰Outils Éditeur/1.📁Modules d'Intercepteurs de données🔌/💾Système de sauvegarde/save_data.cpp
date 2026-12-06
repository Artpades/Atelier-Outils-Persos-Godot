#include "save_data.hpp"

using namespace godot;

#pragma region Constructeur/Destructeur
// Crée un save config à sa construction
SaveData::SaveData() { file_config.instantiate(); }
#pragma endregion

#pragma region Getters/Setters
String SaveData::get_system_id() const { return system_id; }
void SaveData::set_system_id(const String &p_id) { system_id = p_id; }
Dictionary SaveData::get_data() const { return data; }
void SaveData::set_data(const Dictionary &p_data) { data = p_data; }

bool SaveData::get_is_encrypted() const { return is_encrypted; }
void SaveData::set_is_encrypted(bool p_encrypted) { is_encrypted = p_encrypted; }

String SaveData::get_encryption_key() const { return encryption_key; }
void SaveData::set_encryption_key(const String &p_key) { encryption_key = p_key; }

Ref<SaveConfig> SaveData::get_file_config() const { return file_config; }
void SaveData::set_file_config(const Ref<SaveConfig> &p_config) { file_config = p_config; }
#pragma endregion

void SaveData::_bind_methods()
{

    ClassDB::bind_method(D_METHOD("set_system_id", "id"), &SaveData::set_system_id);
    ClassDB::bind_method(D_METHOD("get_system_id"), &SaveData::get_system_id);
    ClassDB::bind_method(D_METHOD("set_data", "data"), &SaveData::set_data);
    ClassDB::bind_method(D_METHOD("get_data"), &SaveData::get_data);
    ClassDB::bind_method(D_METHOD("set_is_encrypted", "encrypted"), &SaveData::set_is_encrypted);
    ClassDB::bind_method(D_METHOD("get_is_encrypted"), &SaveData::get_is_encrypted);
    ClassDB::bind_method(D_METHOD("set_encryption_key", "key"), &SaveData::set_encryption_key);
    ClassDB::bind_method(D_METHOD("get_encryption_key"), &SaveData::get_encryption_key);
    ClassDB::bind_method(D_METHOD("set_file_config", "config"), &SaveData::set_file_config);
    ClassDB::bind_method(D_METHOD("get_file_config"), &SaveData::get_file_config);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "system_id"), "set_system_id", "get_system_id");
    ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "data"), "set_data", "get_data");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "is_encrypted"), "set_is_encrypted", "get_is_encrypted");
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "encryption_key"), "set_encryption_key", "get_encryption_key");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "file_config", PROPERTY_HINT_RESOURCE_TYPE, "SaveConfig"), "set_file_config", "get_file_config");
}