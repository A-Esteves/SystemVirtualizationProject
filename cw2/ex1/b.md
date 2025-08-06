### Exercise 1

**b) Suppose AMD wants to support virtual address spaces of 512 PB. What changes would need to be made to Figure 5.18? How many different "Page-Map Level-5" tables could then exist for a single process? Read sections 1.1.3 and 5.3.1 and indicate the ranges of canonical addresses for the proposed extension.
**

----

**Changes to be made to Figure 5.18**

Para suportar um espaço de endereçamento virtual de 512 PiB temos de alterar o atual espaço endereçado por 57 bits (espaço de endereços de 128PiB) para um endereçado com 59 bits.
Com o objetivo de manter a correspondencia de 1 bit em offset do espaço fisico de enderaçamento para 1 byte do endereço da pagina fisica de
modo a manter a sua eficiencia (visto que a maioria dos tipos comuns como o char sao 1Byte), seguimos a logica seguinte:
- Cada nivel de pagina tem de ter o mesmo numero de entradas (para o mapeamento de um nivel para o outro nao ter overlap)
- O offset do espaço de endereçamento fisico precisa de mais 3 bits do que o offset dos niveis das paginas:
-- Cada pagina tem 2^page_offset_bit entradas
-- Cada pagina tem tamangoo 2^page_offset_bit entradas x 64 bits = 2^page_offset_bit x 2³ Bytes = 2^(page_offset_bit x 2³) Bytes 

Chegamos a seguinte equaçao:

*offset_bits = page_offset_bit + 3*

*offset_bits + page_offset_bit x total_page_levels = 59 <=>*
*3 + page_offset_bit x total_page_levels + 1 = 59 <=>*
*page_offset_bit = 56 / (total_page_levels + 1) <=>*

Resolvendo temos:

total_page_levels | page_offset_bit 
				1 | 28
				2 | X (18.66)
				3 | 14
				4 | X (11.2)
				5 | X (9.33)
				6 | 8

Sendo impossivel ter a estrutura pretendida com apenas 5 niveis vamos adicionar mais 1, o Page-Level 6.
Sendo que assim ficamos com a seguinte espaço de endereço virtual:

offset: 0..10 (2Kb)
page1: 11..18 (2KB)
page2: 19..26 (2KB)
page3: 27..34 (2KB)
page4: 35..42 (2KB)
page5: 43..50 (2KB)
page6: 51..58 (2KB)
sign ext: 59..63 

Com este novo esquema conseguimos suportar 512 PiB mantendo o mapeamento de 1Bit para 1Byte.
Mas este esquema implica incluir mais um nivel de pagina e implica reduzir o tamanho da pagina fisica de 4KB para 2KB
E que o CR3 agora aponta para a Page level 6 table e esta para a Pagina Level 5 table.

**Maximum number of "Page-Map Level-5" tables per process**

Cada entrada da Page Level 6 aponta para uma tabela Page Level 5.
Temos 256 (2⁸) entradas, ou seja, podemos ter no maximo 256 Page Level 5 Tables

**Ranges of canonical addresses**

Em AMD64 o endereços canonicos sao compostos por 2 ranges. Isto porque todos os bits do sign extension têm de ser igual ao bit de maior peso do espaço utilizado.
Ou seja, no nosso caso: Todos os bits de 63..58 têm de ser ou 0 ou 1.

Logo ficamos com estas 2 ranges:
0: 0 a (2⁵⁸-1) = 0x0000 0000 0000 0000 .. 0x07FF FFFF FFFF FFFF 
1: (2⁶⁴-(2⁵⁸)) a (2⁶⁴-1) = 0xF800 0000 0000 0000 .. 0xFFFF FFFF FFFF FFFF 
