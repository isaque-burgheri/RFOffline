// Include after catalogo_ui.inl: uses FoldSearch(), Queue() and confirmation.
static void Monsters() {
    static char query[128]={};
    static int filter=0, selected=-1, count=1;
    static std::string previous;
    static std::vector<int> matches;
    const char* filters[]={"Favoritos para testes","Todos","Pit Bosses / Bosses","Normais","Ace / Champion / Elite / Hero","Especiais / bloqueados (consulta)"};
    ImGui::TextWrapped("Monstros da base local. Invocação ao redor do personagem: use uma área afastada de NPCs e de outros jogadores.");
    ImGui::TextDisabled("%d códigos únicos. HSK, nomes suspeitos de guarda e códigos ambíguos: consulta.",rf_monsters::kMonsterCount);
    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##monsterSearch","Buscar nome em português, inglês ou código...",query,sizeof(query));
    ImGui::SetNextItemWidth(320); ImGui::Combo("Grupo",&filter,filters,6);
    std::string needle=FoldSearch(query), key=needle+"|"+std::to_string(filter);
    if(previous!=key) {
        previous=key; matches.clear(); selected=-1;
        for(int i=0;i<rf_monsters::kMonsterCount;i++) {
            const auto& m=rf_monsters::kMonsters[i];
            if(filter==0 && !m.favorite) continue;
            if(filter==2 && !m.boss) continue;
            if(filter==3 && (m.grade!=0 || m.blocked)) continue;
            if(filter==4 && (m.grade==0 || m.boss || m.blocked)) continue;
            if(filter==5 && !m.blocked) continue;
            if(!needle.empty() && std::string(m.search).find(needle)==std::string::npos) continue;
            matches.push_back(i);
        }
    }
    ImGui::TextDisabled("%d resultados",static_cast<int>(matches.size()));
    float height=std::max(100.0f,ImGui::GetContentRegionAvail().y-205);
    if(ImGui::BeginTable("monsterCatalog",4,ImGuiTableFlags_ScrollY|ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerH,ImVec2(0,height))) {
        ImGui::TableSetupColumn("##portrait",ImGuiTableColumnFlags_WidthFixed,38);
        ImGui::TableSetupColumn("Monstro",ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Código",ImGuiTableColumnFlags_WidthFixed,85);
        ImGui::TableSetupColumn("Tipo / nível",ImGuiTableColumnFlags_WidthFixed,135);
        ImGui::TableSetupScrollFreeze(0,1); ImGui::TableHeadersRow();
        ImGuiListClipper clipper; clipper.Begin(static_cast<int>(matches.size()));
        while(clipper.Step()) for(int row=clipper.DisplayStart;row<clipper.DisplayEnd;row++) {
            int index=matches[row]; const auto& m=rf_monsters::kMonsters[index];
            ImGui::PushID(index); ImGui::TableNextRow(); ImGui::TableNextColumn();
            MonsterIcon(m.code,m.boss); ImGui::TableNextColumn();
            if(ImGui::Selectable(m.name,selected==index,ImGuiSelectableFlags_SpanAllColumns,ImVec2(0,32))) selected=index;
            if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s\n%s",m.english,m.note);
            ImGui::TableNextColumn(); ImGui::TextUnformatted(m.code);
            ImGui::TableNextColumn(); ImGui::Text("%s / %d",m.category,m.level);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if(selected>=0) {
        const auto& m=rf_monsters::kMonsters[selected];
        MonsterIcon(m.code,m.boss,64); ImGui::SameLine(); ImGui::BeginGroup();
        ImGui::TextWrapped("%s | %s | nível %d | HP base %.0f",m.english,m.code,m.level,m.hp);
        ImGui::TextWrapped("%s",m.note);
        ImGui::EndGroup();
        if(m.boss) { count=1; ImGui::TextUnformatted("Quantidade: 1 (Boss)"); }
        else { ImGui::SetNextItemWidth(110); ImGui::InputInt("Quantidade",&count); count=std::clamp(count,1,10); }
        ImGui::BeginDisabled(m.blocked);
        if(ImGui::Button("Invocar selecionado (confirmar)",ImVec2(-1,34)))
            confirmation="%moncall "+std::string(m.code)+" "+std::to_string(count);
        ImGui::EndDisabled();
    } else ImGui::TextWrapped("Selecione um alvo. Não se garante funcionamento de IA, drops ou comportamento de cada registro sem teste no jogo.");
    ImGui::Separator();
    if(ImGui::Button("Curar HP / FP / SP")) Queue("%heal");
    ImGui::SameLine(); if(ImGui::Button("Alternar imortalidade")) Queue("%neverdie");
    if(ImGui::IsItemHovered()) ImGui::SetTooltip("É um toggle: confira ON/OFF na resposta do servidor. Não revive personagem morto.");
    if(ImGui::Button("Alternar golpe mortal")) Queue("%matchless");
    ImGui::SameLine(); if(ImGui::Button("Alternar drop completo")) Queue("%beggar");
    ImGui::TextWrapped("%s","Modos alternam ao repetir o comando. %fullmiracle e %no ... não são os nomes usados nesta versão. Não há limpeza global de monstros neste painel.");
}
