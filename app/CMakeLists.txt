# O alvo receberá as fontes e a integração com FTXUI na etapa da TUI.
add_library(app INTERFACE)
target_link_libraries(app INTERFACE io simulacao)
