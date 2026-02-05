#include "TagManager.h"

#include <algorithm>
#include <cassert>

void TagManager::RegisterObject(ObjectId id) {
  id_to_tags_[id];
}

void TagManager::UnregisterObject(ObjectId id) {
  id_to_tags_.erase(id);
}

bool TagManager::IsRegistered(ObjectId id) const {
  return id_to_tags_.count(id) > 0;
}

bool TagManager::AddTag(ObjectId id, std::string_view tag) {
  return id_to_tags_[id].insert(std::string(tag)).second;
}

bool TagManager::RemoveTag(ObjectId id, std::string_view tag) {
  return id_to_tags_[id].erase(std::string(tag)) > 0;
}

bool TagManager::HasTag(ObjectId id, std::string_view tag) const {
  auto it = id_to_tags_.find(id);
  return it != id_to_tags_.end() && it->second.count(std::string(tag)) > 0;
}

std::vector<TagManager::ObjectId> TagManager::FindAny(std::string_view tag) const {
  return {};
}

std::vector<TagManager::ObjectId>
TagManager::FindAll(const std::vector<std::string_view>&) const {
  return {};
}

std::vector<TagManager::ObjectId>
TagManager::FindAllExcept(const std::vector<std::string_view>&,
                          const std::vector<std::string_view>&) const {
  return {};
}

std::size_t TagManager::Count(std::string_view) const {
  return 0;
}

std::vector<std::string> TagManager::GetTags(ObjectId id) const {
  auto it = id_to_tags_.find(id);
  if (it == id_to_tags_.end()) return {};
  return {it->second.begin(), it->second.end()};
}

void TagManager::Clear() {
  tag_to_ids_.clear();
  id_to_tags_.clear();
}

bool TagManager::IsValidTag(std::string_view tag) {
  return !tag.empty();
}
