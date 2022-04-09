//
// Created by janek on 25.02.22.
//

#include "SharedProperties.h"

SharedProperties::SharedProperties() : camera_position_properties{}
{ }

fn SharedProperties::getProperty(LinkToken token) -> Option<LinkProperty> {
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch (token.type) {
        case PropertyLinkType::CAMERA_POS:
            if (token.id < camera_position_properties.size()) {
                let& element{ camera_position_properties[token.id] };
                if (element.generation == token.generation && !element.free) {
                    return element.data;
                }
            }
            break;
        case PropertyLinkType::TRANSFER_FUNCTION:
            if (token.id < trans_fn_properties.size()) {
                let& element{ trans_fn_properties[token.id] };
                if (element.generation == token.generation && !element.free) {
                    return element.data;
                }
            }
            break;
    }
    return None;
}

fn SharedProperties::getLinkedRenderers(LinkToken token) -> Option<std::shared_ptr<std::vector<RendererIndex>>> {
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch (token.type) {
        case PropertyLinkType::CAMERA_POS:
            if (token.id < camera_position_properties.size()) {
                let& element{ camera_position_properties[token.id] };
                if (element.generation == token.generation && !element.free) {
                    return element.linked_renderers;
                }
            }
            break;
        case PropertyLinkType::TRANSFER_FUNCTION:
            if (token.id < trans_fn_properties.size()) {
                let& element{ trans_fn_properties[token.id] };
                if (element.generation == token.generation && !element.free) {
                    return element.linked_renderers;
                }
            }
            break;
    }
    return None;
}

fn SharedProperties::requestToken(PropertyLinkType linkType) -> LinkToken {
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch (linkType) {
        case PropertyLinkType::CAMERA_POS: {
            for (auto[i, element] : camera_position_properties | enumerate | FILTER(it.second.free)) {
                element.data = std::make_shared<CameraPosition>();
                element.generation++;
                return LinkToken { linkType, static_cast<u8>(i), element.generation };
            }
            LinkToken newToken{ linkType, static_cast<u8>(camera_position_properties.size()), 0 };
            camera_position_properties.emplace_back(std::make_shared<CameraPosition>(), static_cast<u8>(0), std::make_shared<std::vector<RendererIndex>>(), false);
            return newToken;
        }
        case PropertyLinkType::TRANSFER_FUNCTION: {
            for (auto[i, element] : trans_fn_properties | enumerate | FILTER(it.second.free)) {
                element.data = std::make_shared<TransFn>();
                element.generation++;
                return LinkToken { linkType, static_cast<u8>(i), element.generation };
            }
            LinkToken newToken{ linkType, static_cast<u8>(trans_fn_properties.size()), 0 };
            trans_fn_properties.emplace_back(std::make_shared<TransFn>(), static_cast<u8>(0), std::make_shared<std::vector<RendererIndex>>(), false);
            return newToken;
        }
        default:
            qFatal("switch-case is missing other cases");
    }
}

fn SharedProperties::removeToken(LinkToken token) -> bool {
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch(token.linkType()) {
        case PropertyLinkType::CAMERA_POS: {
            if (token.id < camera_position_properties.size()) {
                auto& element{ camera_position_properties[token.id] };
                if (!element.free && element.generation == token.generation) {
                    if (element.linked_renderers->empty()) {
                        element.data = std::make_shared<CameraPosition>();
                        element.free = true;
                        return true;
                    }
                }
            }
            break;
        }
        case PropertyLinkType::TRANSFER_FUNCTION: {
            if (token.id < trans_fn_properties.size()) {
                auto& element{ trans_fn_properties[token.id] };
                if (!element.free && element.generation == token.generation) {
                    if (element.linked_renderers->empty()) {
                        element.data = std::make_shared<TransFn>();
                        element.free = true;
                        return true;
                    }
                }
            }
            break;
        }
    }
    return false;
}

fn SharedProperties::tokenInUse(LinkToken token) -> bool {
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch(token.linkType()) {
        case PropertyLinkType::CAMERA_POS: {
            if (token.id < camera_position_properties.size()) {
                auto& element{ camera_position_properties[token.id] };
                if (!element.free && element.generation == token.generation) {
                    return !element.linked_renderers->empty();
                }
            }
            break;
        }
        case PropertyLinkType::TRANSFER_FUNCTION: {
            if (token.id < trans_fn_properties.size()) {
                auto& element{ trans_fn_properties[token.id] };
                if (!element.free && element.generation == token.generation) {
                    return !element.linked_renderers->empty();
                }
            }
            break;
        }
    }
    return false;
}



fn SharedProperties::addLink(LinkToken token, RendererIndex index) -> Option<std::pair<LinkProperty, bool>> {
    if (isLinked(token.type, index)) {
        return None;
    }
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch(token.type) {
        case PropertyLinkType::CAMERA_POS:
            if (token.id < camera_position_properties.size()) {
                let& element{ camera_position_properties[token.id] };
                let end{ element.linked_renderers->end() };
                if (element.generation == token.generation && !element.free && std::find(element.linked_renderers->begin(), end, index) == end) {
                    element.linked_renderers->push_back(index);
                    return std::make_pair(element.data, element.linked_renderers->size() == 1);
                }
            }
            break;
        case PropertyLinkType::TRANSFER_FUNCTION:
            if (token.id < trans_fn_properties.size()) {
                let& element{ trans_fn_properties[token.id] };
                let end{ element.linked_renderers->end() };
                if (element.generation == token.generation && !element.free && std::find(element.linked_renderers->begin(), end, index) == end) {
                    element.linked_renderers->push_back(index);
                    return std::make_pair(element.data, element.linked_renderers->size() == 1);
                }
            }
            break;
    }
    return None;
}

fn SharedProperties::removeLink(LinkToken token, RendererIndex index) -> bool {
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch(token.type) {
        case PropertyLinkType::CAMERA_POS:
            if (token.id < camera_position_properties.size()) {
                auto& element{ camera_position_properties[token.id] };
                if (element.generation == token.generation && !element.free) {
                    let it{ std::remove(element.linked_renderers->begin(), element.linked_renderers->end(), index) };
                    element.linked_renderers->erase(it, element.linked_renderers->end());
                    return element.linked_renderers->empty();
                }
            }
            return false;
        case PropertyLinkType::TRANSFER_FUNCTION:
            if (token.id < trans_fn_properties.size()) {
                auto& element{ trans_fn_properties[token.id] };
                if (element.generation == token.generation && !element.free) {
                    let it{ std::remove(element.linked_renderers->begin(), element.linked_renderers->end(), index) };
                    element.linked_renderers->erase(it, element.linked_renderers->end());
                    return element.linked_renderers->empty();
                }
            }
            return false;
    }
    qFatal("switch-case is missing other cases");
}

fn SharedProperties::isLinked(PropertyLinkType linkType, RendererIndex index) -> bool {
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch(linkType) {
        case PropertyLinkType::CAMERA_POS:
            for (let& element : camera_position_properties) {
                let end{ element.linked_renderers->end() };
                if (std::find(element.linked_renderers->begin(), end, index) != end) {
                    return true;
                }
            }
            break;
        case PropertyLinkType::TRANSFER_FUNCTION:
            for (let& element : trans_fn_properties) {
                let end{ element.linked_renderers->end() };
                if (std::find(element.linked_renderers->begin(), end, index) != end) {
                    return true;
                }
            }
            break;
    }
    return false;
}

fn SharedProperties::removeAllLinks(RendererIndex idx) -> void {
    static_assert(PROPERTY_LINK_COUNT == 2, "consider all cases");
    for (let& element : camera_position_properties) {
        let end{ std::remove(element.linked_renderers->begin(), element.linked_renderers->end(), idx) };
        element.linked_renderers->erase(end, element.linked_renderers->end());
    }
    for (let& element : trans_fn_properties) {
        let end{ std::remove(element.linked_renderers->begin(), element.linked_renderers->end(), idx) };
        element.linked_renderers->erase(end, element.linked_renderers->end());
    }
}

