#pragma once
// Lists of fixed-size nodes (gamelib/listman_gen.cpp).

struct nulst_s;

struct nulstnode_s {
    nulst_s *owner;
    nulstnode_s *next;
    nulstnode_s *prev;
    u16 id;       // 0xc
    u16 used : 1; // 0xe
};
