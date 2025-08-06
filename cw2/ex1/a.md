### Exercise 1

**a) Consider Figures 5-18 through 5-23. What changes would need to be made to these figures if the architectural limit for physical memory were to be increased to 64 PB?**

----

Pagemap- traduz enderenco virtual em fisico

52 bits porque nao conta os de deslocamento

é necessário aumentar de 52 bits para 56 bits

2 elevado a 52 - 4PB
2 elevado a 56 - 64PB

o campo "Endereço Físico" nas entradas das tabelas de páginas (PTE, PDE, PDPTE, PML4E) precisaria ser expandido de 40 bits para 44 bits, os 12 primeiros bits ssao o offset

64 bits = deslocamento 12 + 12 flags + 40 fisico

ou seja 

52 = 12 flags + 40 fisico

56 = 12 flags + 44 fisicos

PML4 (Page Map Level 4):

    É o primeiro nível da hierarquia. Usa 9 bits do endereço virtual para escolher uma entrada na tabela PML4. Esta entrada aponta para uma PDP Table.

PDP (Page Directory Pointer Table):

    É o segundo nível. Usa outros 9 bits do endereço virtual (chamados Page Directory Pointer Offset) para selecionar a entrada correta. Esta entrada aponta para uma Page Directory (PD).

PD (Page Directory):

    É o terceiro nível. Usa mais 9 bits do endereço virtual para escolher uma entrada na tabela Page Directory. Esta entrada aponta para uma Page Table (PT).

PT (Page Table):

    É o quarto nível. Usa os últimos 9 bits da parte hierárquica do endereço virtual para encontrar a entrada correta na Page Table. Esta entrada aponta para a página de memória física.

Page Offset:

    São os últimos 12 bits do endereço virtual. Eles indicam o deslocamento exato dentro da página de 4 KB na memória física.
