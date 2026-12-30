#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace bt3 {

struct Vec3 {
    float x{0.0F};
    float y{0.0F};
    float z{0.0F};
};

using NodeId = std::uint32_t;

struct SceneNode {
    NodeId id{0};
    std::string name;
    std::optional<NodeId> parent;
    Vec3 local_position{};
};

class SceneGraph final {
public:
    NodeId create_node(std::string name, std::optional<NodeId> parent = std::nullopt);
    bool set_local_position(NodeId id, Vec3 position);
    std::optional<Vec3> world_position(NodeId id) const;
    const SceneNode* find(NodeId id) const noexcept;
    std::size_t size() const noexcept;

private:
    std::vector<SceneNode> nodes_;
};

enum class ResourceKind : std::uint8_t {
    Unknown = 0,
    Texture,
    Model,
    Animation,
    Audio,
    Stage
};

struct ResourceEntry {
    std::uint32_t id{0};
    ResourceKind kind{ResourceKind::Unknown};
    std::string relative_path;
};

class ResourceCatalog final {
public:
    std::optional<std::uint32_t> add(ResourceKind kind, std::string relative_path);
    const ResourceEntry* find(std::uint32_t id) const noexcept;
    std::size_t size() const noexcept;

private:
    std::vector<ResourceEntry> entries_;
};

std::string runtime_diagnostics();

} // namespace bt3
