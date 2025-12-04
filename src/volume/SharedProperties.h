//
// Created by janek on 25.02.22.
//

#ifndef VIS_PROJECT_SHAREDPROPERTIES_H
#define VIS_PROJECT_SHAREDPROPERTIES_H

#include <vector>
#include <array>

#include "property_link.h"
#include "LinkToken.h"
#include "RendererIndex.h"
#include "property_link_count.h"
#include "../oxidize.h"


class SharedProperties {
    NO_COPY(SharedProperties);

    template<Property Data>
    class PropertyElement {
    public:
        inline PropertyElement(
                std::shared_ptr<Data> data,
                u8 generation,
                std::shared_ptr<std::vector<RendererIndex>> linkedRenderers,
                bool free
        ) :
                data{std::move(data)},
                generation{generation},
                linked_renderers{std::move(linkedRenderers)},
                free{free}
        {}

    private:

        std::shared_ptr<Data> data;
        u8 generation{};
        std::shared_ptr<std::vector<RendererIndex>> linked_renderers;
        bool free{ true };

        friend class SharedProperties;
    };

public:
    SharedProperties();

    auto requestToken(PropertyLinkType linkType) -> LinkToken;
    auto removeToken(LinkToken token) -> bool;
    auto tokenInUse(LinkToken token) -> bool;
    auto getProperty(LinkToken token) -> Option<LinkProperty>;
    auto getLinkedRenderers(LinkToken token) -> Option<std::shared_ptr<std::vector<RendererIndex>>>;
    auto addLink(LinkToken token, RendererIndex index) -> Option<std::pair<LinkProperty, bool>>;
    auto removeLink(LinkToken token, RendererIndex index) -> bool;
    auto isLinked(PropertyLinkType linkType, RendererIndex index) -> bool;
    auto removeAllLinks(RendererIndex idx) -> void;

private:
    template<Property P>
    auto getCheckedElement(std::vector<PropertyElement<P>>& properties, LinkToken token) -> PropertyElement<P>*;

    template<Property P>
    auto requestLinkToken(std::vector<PropertyElement<P>>& properties) -> LinkToken;

    template<Property P>
    auto removeLinkToken(std::vector<PropertyElement<P>>& properties, LinkToken token) -> bool;

    template<Property P>
    auto addLink(std::vector<PropertyElement<P>>& properties, LinkToken token, RendererIndex rIdx) -> Option<std::pair<LinkProperty, bool>>;

    template<Property P>
    auto removeLink(std::vector<PropertyElement<P>>& properties, LinkToken token, RendererIndex rIdx) -> bool;

    template<Property P>
    auto isLinked(std::vector<PropertyElement<P>>& properties, RendererIndex rIdx) -> bool;

    template<Property P>
    auto removeAllLinks(std::vector<PropertyElement<P>>& properties, RendererIndex rIdx) -> void;

private:
    static_assert(PROPERTY_LINK_COUNT == 5, "include other properties");
    std::vector<PropertyElement<CameraPosition>> camera_position_properties;
    std::vector<PropertyElement<CameraZoom>> camera_zoom_properties;
    std::vector<PropertyElement<TransFn>> trans_fn_properties;
    std::vector<PropertyElement<SlicePositions>> slice_positions_properties;
    std::vector<PropertyElement<Light>> light_properties;
};



#endif //VIS_PROJECT_SHAREDPROPERTIES_H
