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
                Data data,
                u8 generation,
                std::shared_ptr<std::vector<RendererIndex>> linkedRenderers,
                bool free
        ) :
                data{data},
                generation{generation},
                linked_renderers{std::move(linkedRenderers)},
                free{free}
        {}

    private:

        Data data;
        u8 generation{};
        std::shared_ptr<std::vector<RendererIndex>> linked_renderers;
        bool free{ true };

        friend class SharedProperties;
    };

public:
    SharedProperties();

    fn requestToken(PropertyLinkType linkType) -> LinkToken;
    fn removeToken(LinkToken token) -> bool;
    fn tokenInUse(LinkToken token) -> bool;
    fn getProperty(LinkToken token) -> Option<LinkProperty>;
    fn getLinkedRenderers(LinkToken token) -> Option<std::shared_ptr<std::vector<RendererIndex>>>;
    fn addLink(LinkToken token, RendererIndex index) -> Option<std::pair<LinkProperty, bool>>;
    fn removeLink(LinkToken token, RendererIndex index) -> bool;
    fn isLinked(PropertyLinkType linkType, RendererIndex index) -> bool;
    fn removeAllLinks(RendererIndex idx) -> void;

private:
    static_assert(PROPERTY_LINK_COUNT == 2, "include other properties");
    std::vector<PropertyElement<CameraPositionProperty>> camera_position_properties;
    std::vector<PropertyElement<TransFnProperty>> trans_fn_properties;
};



#endif //VIS_PROJECT_SHAREDPROPERTIES_H
