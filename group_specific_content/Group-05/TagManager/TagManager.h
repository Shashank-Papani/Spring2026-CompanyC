#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class TagManager {
public:
  using ObjectId = std::uint64_t;

  void RegisterObject(ObjectId id);
  void UnregisterObject(ObjectId id);
  bool IsRegistered(ObjectId id) const;

  bool AddTag(ObjectId id, std::string_view tag);
  bool RemoveTag(ObjectId id, std::string_view tag);
  bool HasTag(ObjectId id, std::string_view tag) const;

  std::vector<ObjectId> FindAny(std::string_view tag) const;

  std::vector<ObjectId> FindAll(const std::vector<std::string_view>& must_have) const;

  std::vector<ObjectId> FindAllExcept(const std::vector<std::string_view>& must_have,
                                      const std::vector<std::string_view>& must_not_have) const;

  std::size_t Count(std::string_view tag) const;
  std::vector<std::string> GetTags(ObjectId id) const;

  void Clear();

private:
  static bool IsValidTag(std::string_view tag);

  std::unordered_map<std::string, std::unordered_set<ObjectId>> tag_to_ids_;

  std::unordered_map<ObjectId, std::unordered_set<std::string>> id_to_tags_;
};