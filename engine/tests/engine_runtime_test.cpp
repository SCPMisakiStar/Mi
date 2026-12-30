#include "engine_runtime.hpp"

#include <cassert>
#include <cmath>
#include <limits>

int main() {
    bt3::SceneGraph scene;
    const auto root = scene.create_node("root");
    const auto child = scene.create_node("child", root);
    assert(root == 1 && child == 2);
    assert(scene.create_node("orphan", 99) == 0);
    assert(scene.set_local_position(root, {1.0F, 2.0F, 3.0F}));
    assert(scene.set_local_position(child, {4.0F, 5.0F, 6.0F}));
    const auto world = scene.world_position(child);
    assert(world && world->x == 5.0F && world->y == 7.0F && world->z == 9.0F);
    assert(!scene.world_position(99));
    assert(!scene.set_local_position(child, {NAN, 0.0F, 0.0F}));

    bt3::ResourceCatalog catalog;
    const auto model = catalog.add(bt3::ResourceKind::Model, "characters/goku.model");
    assert(model && *model == 1);
    assert(catalog.find(*model)->kind == bt3::ResourceKind::Model);
    assert(!catalog.add(bt3::ResourceKind::Texture, "../outside.bin"));
    assert(!catalog.add(bt3::ResourceKind::Texture, "/absolute.bin"));
    assert(!catalog.add(bt3::ResourceKind::Texture, "characters/goku.model"));
    assert(!catalog.add(bt3::ResourceKind::Unknown, "unknown.bin"));
    assert(catalog.size() == 1);
    return 0;
}
