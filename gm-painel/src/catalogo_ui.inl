struct CatalogItem {
    std::string code, name, english, category, search, note;
    int race=0, level=0, upgrade=0;
    bool active=false;
};
static std::vector<CatalogItem> fullCatalog;
static std::vector<std::string> catalogCategories={"Todas as categorias"};
static bool catalogLoaded=false;
static int catalogActive=0;
static void LoadCatalog() {
    if(catalogLoaded) return;
    catalogLoaded=true;
    std::ifstream file("gm-catalogo.tsv",std::ios::binary);
    std::string line;
    if(!std::getline(file,line) || line.rfind("# RFOffline item catalog v1:",0)!=0) return;
    while(std::getline(file,line) && fullCatalog.size()<200000) {
        if(line.size()>8192) continue;
        if(!line.empty() && line.back()=='\r') line.pop_back();
        std::vector<std::string> fields;
        size_t start=0, end;
        while((end=line.find('\t',start))!=std::string::npos) { fields.push_back(line.substr(start,end-start)); start=end+1; }
        fields.push_back(line.substr(start));
        if(fields.size()!=10 || fields[0].empty() || fields[0].size()>32) continue;
        bool valid=true;
        for(unsigned char c:fields[0]) if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9'))) valid=false;
        if(!valid) continue;
        CatalogItem item;
        item.code=fields[0]; item.name=fields[1]; item.english=fields[2]; item.category=fields[3];
        item.race=atoi(fields[4].c_str()); item.active=fields[5]=="1"; item.level=atoi(fields[6].c_str());
        item.upgrade=atoi(fields[7].c_str()); item.search=fields[8]; item.note=fields[9];
        if(std::find(catalogCategories.begin(),catalogCategories.end(),item.category)==catalogCategories.end())
            catalogCategories.push_back(item.category);
        if(item.active) ++catalogActive;
        fullCatalog.push_back(std::move(item));
    }
    Log("Catálogo completo carregado do arquivo local.");
}
static std::string FoldSearch(const char* value) {
    int n=MultiByteToWideChar(CP_UTF8,0,value,-1,nullptr,0);
    if(n<=0) return {};
    std::vector<wchar_t> wide(n);
    MultiByteToWideChar(CP_UTF8,0,value,-1,wide.data(),n);
    std::string result;
    for(wchar_t c:wide) {
        if(c>=0x00C0 && c<=0x00DE && c!=0x00D7) c+=32;
        c=static_cast<wchar_t>(towlower(c));
        if(c==0) break;
        if(c>=L'à'&&c<=L'å') c=L'a';
        else if(c>=L'è'&&c<=L'ë') c=L'e';
        else if(c>=L'ì'&&c<=L'ï') c=L'i';
        else if(c>=L'ò'&&c<=L'ö') c=L'o';
        else if(c>=L'ù'&&c<=L'ü') c=L'u';
        else if(c==L'ç') c=L'c'; else if(c==L'ñ') c=L'n';
        if(c<128) result.push_back(static_cast<char>(c));
    }
    return result;
}
struct CatalogView {
    char query[128]={};
    int race=0, category=0, group=0, selected=-1;
    bool onlyActive=true;
    std::string previous;
    std::vector<int> matches;
};
static CatalogView itemView, upgradeView;
static void CatalogList(CatalogView& view,bool upgrades) {
    LoadCatalog();
    if(fullCatalog.empty()) {
        ImGui::TextWrapped("Catálogo completo ausente. Feche o RF e execute Ativar-Painel-GM.cmd para instalar gm-catalogo.tsv.");
        if(!upgrades) LegacyItems();
        return;
    }
    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##search","Buscar em português, inglês ou pelo código...",view.query,sizeof(view.query));
    if(upgrades) {
        const char* groups[]={"Todos os upgrades","Talics / Tálicas","Gemas avulsas","Pacotes de gemas","Aprimorador"};
        ImGui::SetNextItemWidth(240); ImGui::Combo("Grupo",&view.group,groups,5);
    } else {
        if(ImGui::BeginCombo("Categoria",catalogCategories[view.category].c_str())) {
            for(size_t i=0;i<catalogCategories.size();i++)
                if(ImGui::Selectable(catalogCategories[i].c_str(),view.category==static_cast<int>(i))) view.category=static_cast<int>(i);
            ImGui::EndCombo();
        }
        const char* races[]={"Todas","Accretia","Bellato","Cora"};
        ImGui::SetNextItemWidth(150); ImGui::Combo("Raça",&view.race,races,4);
    }
    ImGui::Checkbox("Somente ativos",&view.onlyActive);
    ImGui::SameLine(); ImGui::SetNextItemWidth(100); ImGui::InputInt("Quantidade",&quantity);
    quantity=std::clamp(quantity,1,99);
    std::string query=FoldSearch(view.query);
    std::string key=query+"|"+std::to_string(view.race)+"|"+std::to_string(view.category)+"|"+std::to_string(view.group)+"|"+std::to_string(view.onlyActive);
    if(view.previous!=key) {
        view.previous=key; view.matches.clear(); view.selected=-1;
        for(size_t i=0;i<fullCatalog.size();i++) {
            const auto& item=fullCatalog[i];
            if(view.onlyActive && !item.active) continue;
            if(upgrades && (!item.upgrade || (view.group && item.upgrade!=view.group))) continue;
            if(!upgrades && view.category && item.category!=catalogCategories[view.category]) continue;
            if(!upgrades && view.race && !(item.race & (1<<(view.race-1)))) continue;
            if(!query.empty() && item.search.find(query)==std::string::npos) continue;
            view.matches.push_back(static_cast<int>(i));
        }
    }
    ImGui::TextDisabled("%d resultados | %d códigos locais (%d ativos)",static_cast<int>(view.matches.size()),static_cast<int>(fullCatalog.size()),catalogActive);
    float height=std::max(100.0f,ImGui::GetContentRegionAvail().y-160);
    if(ImGui::BeginTable("fullitems",4,ImGuiTableFlags_ScrollY|ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerH,ImVec2(0,height))) {
        ImGui::TableSetupColumn("##icon",ImGuiTableColumnFlags_WidthFixed,38);
        ImGui::TableSetupColumn("Nome",ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Código",ImGuiTableColumnFlags_WidthFixed,105);
        ImGui::TableSetupColumn("Categoria",ImGuiTableColumnFlags_WidthFixed,145);
        ImGui::TableSetupScrollFreeze(0,1); ImGui::TableHeadersRow();
        ImGuiListClipper clipper; clipper.Begin(static_cast<int>(view.matches.size()));
        while(clipper.Step()) for(int row=clipper.DisplayStart;row<clipper.DisplayEnd;row++) {
            int index=view.matches[row]; const auto& item=fullCatalog[index];
            ImGui::PushID(index); ImGui::TableNextRow(); ImGui::TableNextColumn();
            ItemIcon(item.code.c_str()); ImGui::TableNextColumn();
            if(ImGui::Selectable(item.name.c_str(),view.selected==index,ImGuiSelectableFlags_SpanAllColumns,ImVec2(0,32))) view.selected=index;
            if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s\n%s",item.english.c_str(),item.active?"Ativo na base":"Criação bloqueada; consulte o detalhe do item",item.note.c_str());
            ImGui::TableNextColumn(); ImGui::TextUnformatted(item.code.c_str());
            ImGui::TableNextColumn(); ImGui::TextUnformatted(item.category.c_str()); ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if(view.selected>=0) {
        const auto& item=fullCatalog[view.selected];
        ItemIcon(item.code.c_str(),56); ImGui::SameLine(); ImGui::BeginGroup();
        ImGui::TextWrapped("%s — %s | nível %d",item.name.c_str(),item.english.c_str(),item.level);
        if(!item.note.empty()) ImGui::TextWrapped("%s",item.note.c_str());
        ImGui::EndGroup();
        if(!item.active) ImGui::TextWrapped("Criação bloqueada: item inativo, código duplicado ou ativação não declarada na base.");
        ImGui::BeginDisabled(!item.active);
        if(ImGui::Button("Criar item na mochila",ImVec2(-1,34))) Queue("%* "+item.code+" "+std::to_string(quantity));
        ImGui::EndDisabled();
    } else ImGui::TextWrapped("Selecione um item. Dados locais não garantem que todos os sistemas do item estejam implementados.");
}
static void Items() { CatalogList(itemView,false); }
static void Upgrades() {
    ImGui::TextWrapped("Talics, 16 gemas e pacotes com gemas nas saídas da base local. Pacotes podem sortear conteúdos; não são um kit garantido.");
    if(ImGui::Button("Alternar upgrade garantido (GM)")) Queue("%godhand");
    CatalogList(upgradeView,true);
}
static void AccessoryButton(int index,const char* part) {
    const auto& item=rf_builds::kAccessories[index];
    ImGui::PushID(index);
    ItemIcon(item.code,48); ImGui::SameLine(); ImGui::BeginGroup();
    ImGui::TextWrapped("2x %s: %s",part,item.name);
    ImGui::TextWrapped("Código: %s | Por peça: %s",item.code,item.effects);
    ImGui::EndGroup();
    if(ImGui::Button((std::string("Gerar 2 ")+part).c_str(),ImVec2(-1,32))) Queue("%* "+std::string(item.code)+" 2");
    ImGui::PopID();
}
static void ClassGearList(int group,int characterClass,int armorSet=-1) {
    static int ammoQuantity=99;
    ImGui::PushID(group);
    if(group==3) {
        ImGui::SetNextItemWidth(120); ImGui::InputInt("Quantidade de munição",&ammoQuantity);
        ammoQuantity=std::clamp(ammoQuantity,1,99);
    }
    if(ImGui::BeginTable("gear",4,ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerH|ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("##icon",ImGuiTableColumnFlags_WidthFixed,38);
        ImGui::TableSetupColumn("Equipamento",ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Código / nível",ImGuiTableColumnFlags_WidthFixed,120);
        ImGui::TableSetupColumn("Obter",ImGuiTableColumnFlags_WidthFixed,100);
        ImGui::TableHeadersRow();
        for(int i=0;i<rf_accretia::kGearCount;i++) {
            const auto& item=rf_accretia::kGear[i];
            if(!(item.classMask&(1<<characterClass)) || item.group!=group || (group==0 && item.armorSet!=armorSet)) continue;
            ImGui::PushID(i); ImGui::TableNextRow(); ImGui::TableNextColumn();
            ItemIcon(item.code); ImGui::TableNextColumn();
            ImGui::TextWrapped("%s",item.label);
            if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s\n%s",item.name,item.english,item.note);
            ImGui::TableNextColumn(); ImGui::Text("%s\nNível %d",item.code,item.level);
            ImGui::TableNextColumn();
            int amount=group==3?ammoQuantity:item.quantity;
            ImGui::BeginDisabled(!item.active);
            if(ImGui::Button(("Gerar "+std::to_string(amount)).c_str(),ImVec2(-1,32)))
                Queue("%* "+std::string(item.code)+" "+std::to_string(amount));
            ImGui::EndDisabled();
            if(!item.active) ImGui::TextUnformatted("Consulta");
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::PopID();
}
static void ClassEquipment(int characterClass) {
    static int armorSets[8]={0,4,4,8,8,9,8,8};
    int& armorSet=armorSets[characterClass];
    ImGui::TextWrapped("%s / Accretia — equipamentos para testes. Cada botão cria uma peça; não equipa nem substitui seus itens.",rf_builds::kClasses[characterClass].name);
    ImGui::TextWrapped("Códigos e níveis conferidos na base local. Bônus de conjunto e desempenho não calculados. Passe o mouse nos nomes para ver os detalhes.");
    ImGui::TextWrapped("Respeite os requisitos de PT, classe e nível dos itens. As sugestões não alteram essas regras.");
    if(ImGui::CollapsingHeader("Armaduras por linha de perícia",ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::SetNextItemWidth(-1);
        if(ImGui::BeginCombo("##armorSet",rf_accretia::kArmorSets[armorSet].name)) {
            for(int i=0;i<rf_accretia::kArmorSetCount;i++)
                if((rf_accretia::kArmorSets[i].classMask&(1<<characterClass)) &&
                   ImGui::Selectable(rf_accretia::kArmorSets[i].name,armorSet==i)) armorSet=i;
            ImGui::EndCombo();
        }
        ImGui::TextWrapped("Ancient: Didalos Tactical na base. Archon confirmado: 50. Strength Intense é C, não Archon. Warrior B: 50, pois o set B 55 não está todo ativo.");
        ClassGearList(0,characterClass,armorSet);
    }
    if(ImGui::CollapsingHeader("Armas para a classe")) {
        ImGui::TextWrapped("Relic High locais podem exigir nível 45; armas Intense 55 não são Relic. Confira o tipo de munição e se a arma usa uma ou duas mãos.");
        ClassGearList(1,characterClass);
    }
    if(characterClass==0 && ImGui::CollapsingHeader("Siege Kits: Launcher / Flame, níveis 50 e 55")) {
        ImGui::TextWrapped("Escolha o kit correspondente à arma. Confira o requisito do item antes de usar.");
        ClassGearList(2,characterClass);
    }
    if((characterClass<3 || characterClass>=6) && ImGui::CollapsingHeader("Munição / granadas para a classe")) {
        ImGui::TextWrapped("Use o tipo indicado nos detalhes da arma e da munição. Granadas de suporte não têm o mesmo efeito das ofensivas.");
        ClassGearList(3,characterClass);
    }
    if(characterClass>=5 && ImGui::CollapsingHeader("Escudos: Intense e Superior C")) {
        ImGui::TextWrapped("Escudo exige arma de uma mão. Lançador de granadas e armas de duas mãos não podem ser usados junto do escudo.");
        ClassGearList(5,characterClass);
    }
    if(characterClass>=6 && ImGui::CollapsingHeader("Torres / suporte — consulta")) {
        ImGui::TextWrapped("Torres 50/55 localizadas, mas sem ativação declarada. Criação e montagem não validadas; botões bloqueados.");
        ClassGearList(6,characterClass);
    }
    if(ImGui::CollapsingHeader("Jetpack e capa de GM")) ClassGearList(4,characterClass);
    ImGui::TextWrapped("Para talics, gemas, aprimorador e modo GM de upgrade, use a aba Upgrades. Gerar a arma não aplica +7 automaticamente.");
}
#include "bellato_cora_ui.inl"
static void Recommendations() {
    static int race=0, characterClass=0, build=0;
    const char* races[]={"Accretia","Bellato","Cora"};
    ImGui::SetNextItemWidth(250); ImGui::Combo("Raça",&race,races,3);
    if(race) { OtherRaceRecommendations(race); return; }
    if(ImGui::BeginCombo("Classe",rf_builds::kClasses[characterClass].name)) {
        for(int i=0;i<rf_builds::kClassCount;i++) if(ImGui::Selectable(rf_builds::kClasses[i].name,i==characterClass)) {
            characterClass=i; build=rf_builds::kClasses[i].defaultBuild;
        }
        ImGui::EndCombo();
    }
    ImGui::TextWrapped("Foco: %s. Escolha manual para consulta; não altera sua classe.",rf_builds::kClasses[characterClass].role);
    if(!ImGui::BeginTabBar("recommendationSections")) return;
    if(ImGui::BeginTabItem("Equipamentos")) {
        ClassEquipment(characterClass);
        ImGui::EndTabItem();
    }
    if(ImGui::BeginTabItem("Joias")) {
    if(ImGui::BeginCombo("Combinação",rf_builds::kBuilds[build].title)) {
        for(int i=0;i<rf_builds::kBuildCount;i++) if(ImGui::Selectable(rf_builds::kBuilds[i].title,i==build)) build=i;
        ImGui::EndCombo();
    }
    const auto& selected=rf_builds::kBuilds[build];
    ImGui::TextWrapped("%s",selected.usage);
    ImGui::Separator();
    AccessoryButton(selected.amulet,"amuletos");
    ImGui::Spacing(); AccessoryButton(selected.ring,"anéis");
    ImGui::Separator();
    ImGui::TextWrapped("Referência da lista: %s",selected.reference);
    ImGui::TextWrapped("Bônus totais não confirmados neste servidor. Os códigos, nomes e efeitos por peça acima foram conferidos na base local; confira o resultado equipado.");
    if(*selected.note) ImGui::TextWrapped("%s",selected.note);
    if(ImGui::CollapsingHeader("Brothers: alternativas de anéis")) {
        AccessoryButton(10,"anéis Dagnu"); AccessoryButton(11,"anéis Dagan");
    }
    ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
}
