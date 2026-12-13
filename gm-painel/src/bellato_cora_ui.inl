static bool OtherHasGear(const rf_other::Profile& profile,int group) {
    for(const auto& item:rf_other::kGear)
        if(item.race==profile.race && item.group==group && (item.roles&profile.roleMask)) return true;
    return false;
}
static void OtherGearList(const rf_other::Profile& profile,int group,int armorSet=-1) {
    static int ammunition=99;
    ImGui::PushID(group);
    if(group==3) {
        ImGui::SetNextItemWidth(120); ImGui::InputInt("Quantidade de munição",&ammunition);
        ammunition=std::clamp(ammunition,1,99);
    }
    if(ImGui::BeginTable("otherGear",4,ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerH)) {
        ImGui::TableSetupColumn("##icon",ImGuiTableColumnFlags_WidthFixed,38);
        ImGui::TableSetupColumn("Equipamento",ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Código / nível",ImGuiTableColumnFlags_WidthFixed,120);
        ImGui::TableSetupColumn("Obter",ImGuiTableColumnFlags_WidthFixed,100);
        ImGui::TableHeadersRow();
        int index=0;
        for(const auto& item:rf_other::kGear) {
            ++index;
            if(item.race!=profile.race || item.group!=group) continue;
            if(group==0 ? item.armorSet!=armorSet : !(item.roles&profile.roleMask)) continue;
            ImGui::PushID(index); ImGui::TableNextRow(); ImGui::TableNextColumn();
            ItemIcon(item.code); ImGui::TableNextColumn();
            ImGui::TextWrapped("%s",item.label);
            if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s\n%s",item.name,item.english,item.note);
            ImGui::TableNextColumn(); ImGui::Text("%s\nNível %d",item.code,item.level);
            ImGui::TableNextColumn();
            int count=group==3?ammunition:item.quantity;
            if(ImGui::Button(("Gerar "+std::to_string(count)).c_str(),ImVec2(-1,32)))
                Queue("%* "+std::string(item.code)+" "+std::to_string(count));
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::PopID();
}
static void OtherJewels(int race,int build) {
    static constexpr int pairs[6][2]={{0,4},{1,5},{2,6},{1,6},{0,4},{3,7}};
    static_assert(sizeof(rf_other::kJewels)/sizeof(rf_other::kJewels[0])==16,"Expected eight jewels per race");
    for(int part=0;part<2;part++) {
        const auto& item=rf_other::kJewels[(race-1)*8+pairs[build][part]];
        ImGui::PushID(part); ItemIcon(item.code,48); ImGui::SameLine(); ImGui::BeginGroup();
        ImGui::TextWrapped("2x %s",item.name);
        ImGui::TextWrapped("%s | Por peça: %s",item.code,item.effects);
        ImGui::EndGroup();
        if(ImGui::Button(part?"Gerar 2 anéis":"Gerar 2 amuletos",ImVec2(-1,32)))
            Queue("%* "+std::string(item.code)+" 2");
        ImGui::PopID(); ImGui::Spacing();
    }
    if(build==4) ImGui::TextWrapped("Alternativa HDH para comparar: o bracelete 30/30 da tabela enviada não foi confirmado. Não se atribui o bônus dele a estes anéis.");
    ImGui::TextWrapped("Efeitos individuais conferidos na base local. Totais do conjunto não calculados: confira o personagem equipado; valores de outras tabelas podem variar.");
}
static void OtherRaceRecommendations(int race) {
    static int selectedProfile[2]={0,11};
    static int selectedArmor[21]={};
    static int selectedBuild[21]={};
    static bool initialized=false;
    if(!initialized) {
        for(int n=0;n<21;n++) selectedBuild[n]=rf_other::kProfiles[n].defaultBuild;
        initialized=true;
    }
    ImGui::PushID(race);
    int& profileIndex=selectedProfile[race-1];
    if(ImGui::BeginCombo("Classe",rf_other::kProfiles[profileIndex].name)) {
        for(int n=0;n<21;n++) if(rf_other::kProfiles[n].race==race &&
            ImGui::Selectable(rf_other::kProfiles[n].name,n==profileIndex)) profileIndex=n;
        ImGui::EndCombo();
    }
    const auto& profile=rf_other::kProfiles[profileIndex];
    ImGui::TextWrapped("Foco: %s. Seleção manual para consulta; não altera sua classe.",profile.role);
    if(ImGui::BeginTabBar("otherRecommendations")) {
        if(ImGui::BeginTabItem("Equipamentos")) {
            ImGui::TextWrapped("Peças verificadas para a raça. Gerar não equipa, não aplica +7 e não dispensa PT, nível ou requisitos de classe.");
            int& armor=selectedArmor[profileIndex];
            if(rf_other::kArmorSets[armor].race!=race || rf_other::kArmorSets[armor].family!=profile.family) {
                for(int n=0;n<24;n++) if(rf_other::kArmorSets[n].race==race && rf_other::kArmorSets[n].family==profile.family) { armor=n; break; }
            }
            if(ImGui::CollapsingHeader("Armaduras da classe",ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::SetNextItemWidth(-1);
                if(ImGui::BeginCombo("##otherArmor",rf_other::kArmorSets[armor].name)) {
                    for(int n=0;n<24;n++) if(rf_other::kArmorSets[n].race==race && rf_other::kArmorSets[n].family==profile.family &&
                        ImGui::Selectable(rf_other::kArmorSets[n].name,n==armor)) armor=n;
                    ImGui::EndCombo();
                }
                ImGui::TextWrapped("Ancient: Palmas em Bellato, KnightWalker em Cora. Archon local: nível 50. Strength Intense C não é Archon.");
                OtherGearList(profile,0,armor);
            }
            if(ImGui::CollapsingHeader("Armas para a classe")) {
                ImGui::TextWrapped("Relic High locais podem exigir 45. Intense 55 não é Relic. Confira munição e uma/duas mãos nos detalhes.");
                OtherGearList(profile,1);
            }
            if(OtherHasGear(profile,2) && ImGui::CollapsingHeader("Escudos — arma de uma mão")) {
                ImGui::TextWrapped("Não podem ser usados junto de cajado, arco ou outras armas de duas mãos.");
                OtherGearList(profile,2);
            }
            if(OtherHasGear(profile,3) && ImGui::CollapsingHeader("Munição para arcos / Gatling")) OtherGearList(profile,3);
            if(ImGui::CollapsingHeader("Jetpack / capa")) OtherGearList(profile,4);
            if(profile.roleMask==128) ImGui::TextWrapped("Estes itens são do piloto fora do MAU. Robôs e peças exigem registro e o sistema de MAU; não são concedidos pelos botões de equipamento.");
            if(profile.roleMask==512) ImGui::TextWrapped("Animus e evolução dependem do sistema próprio do Grazier. Gerar cajado ou armadura não concede invocações.");
            if(profile.roleMask==256 || profile.roleMask==1024) ImGui::TextWrapped("Montagem de torres não validada. Não foram inventados códigos de materiais ou permissões de montagem.");
            ImGui::EndTabItem();
        }
        if(ImGui::BeginTabItem("Joias")) {
            const char* choices[]={"Ataque + defesa","Ataque + precisão","Ataque + esquiva","Ataque híbrido","Tanque — alternativa HDH","Vampirismo HDH"};
            ImGui::SetNextItemWidth(-1); ImGui::Combo("Combinação",&selectedBuild[profileIndex],choices,6);
            OtherJewels(race,selectedBuild[profileIndex]); ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::PopID();
}
