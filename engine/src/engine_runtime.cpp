#include "engine_runtime.hpp"

#include <cmath>
#include <sstream>
#include <utility>

namespace bt3 {
namespace {
bool valid_relative_path(const std::string& path) {
    constexpr char separator = static_cast<char>(92);
    if (path.empty() || path.front() == '/' || path.front() == separator) return false;
    if (path.find(':') != std::string::npos || path.find(char{0}) != std::string::npos) return false;
    const std::string separators = std::string("/") + separator;
    std::size_t start = 0;
    while (start <= path.size()) {
        const auto end = path.find_first_of(separators, start);
        const auto part = path.substr(start, end == std::string::npos ? end : end - start);
        if (part == ".." || part.empty()) return false;
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return true;
}
bool finite(const Vec3& value) {
    return std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z);
}
} // namespace

NodeId SceneGraph::create_node(std::string name, std::optional<NodeId> parent) {
    if (name.empty() || (parent && find(*parent) == nullptr)) return 0;
    if (nodes_.size() >= static_cast<std::size_t>(UINT32_MAX)) return 0;
    const NodeId id = static_cast<NodeId>(nodes_.size() + 1);
    nodes_.push_back(SceneNode{id, std::move(name), parent, {}});
    return id;
}

bool SceneGraph::set_local_position(NodeId id, Vec3 position) {
    if (!finite(position) || id == 0 || static_cast<std::size_t>(id) > nodes_.size()) return false;
    nodes_[static_cast<std::size_t>(id - 1)].local_position = position;
    return true;
}

std::optional<Vec3> SceneGraph::world_position(NodeId id) const {
    const auto* node = find(id);
    if (node == nullptr) return std::nullopt;
    Vec3 result{};
    while (node != nullptr) {
        result.x += node->local_position.x;
        result.y += node->local_position.y;
        result.z += node->local_position.z;
        node = node->parent ? find(*node->parent) : nullptr;
    }
    return result;
}

const SceneNode* SceneGraph::find(NodeId id) const noexcept {
    if (id == 0 || static_cast<std::size_t>(id) > nodes_.size()) return nullptr;
    return &nodes_[static_cast<std::size_t>(id - 1)];
}

std::size_t SceneGraph::size() const noexcept { return nodes_.size(); }

std::optional<std::uint32_t> ResourceCatalog::add(ResourceKind kind, std::string relative_path) {
    if (kind == ResourceKind::Unknown || !valid_relative_path(relative_path)) return std::nullopt;
    for (const auto& entry : entries_) {
        if (entry.relative_path == relative_path) return std::nullopt;
    }
    if (entries_.size() >= static_cast<std::size_t>(UINT32_MAX)) return std::nullopt;
    const auto id = static_cast<std::uint32_t>(entries_.size() + 1);
    entries_.push_back(ResourceEntry{id, kind, std::move(relative_path)});
    return id;
}

const ResourceEntry* ResourceCatalog::find(std::uint32_t id) const noexcept {
    if (id == 0 || static_cast<std::size_t>(id) > entries_.size()) return nullptr;
    return &entries_[static_cast<std::size_t>(id - 1)];
}

std::size_t ResourceCatalog::size() const noexcept { return entries_.size(); }

std::string runtime_diagnostics() {
    SceneGraph scene;
    const auto root = scene.create_node("root");
    const auto actor = scene.create_node("actor", root);
    scene.set_local_position(root, Vec3{1.0F, 0.0F, 0.0F});
    scene.set_local_position(actor, Vec3{0.0F, 2.0F, 0.0F});
    ResourceCatalog resources;
    resources.add(ResourceKind::Model, "characters/sample.model");
    const auto world = scene.world_position(actor);
    std::ostringstream out;
    out << "SceneGraph: " << scene.size() << " nodes"
        << " | ResourceCatalog: " << resources.size() << " resource"
        << " | Actor world: "
        << (world ? world->x : 0.0F) << ","
        << (world ? world->y : 0.0F) << ","
        << (world ? world->z : 0.0F);
    return out.str();
}

} // namespace bt3
