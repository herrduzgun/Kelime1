#ifndef WORDS_H
#define WORDS_H

#include <stdint.h>

static const char WORDS[][6] = {
    "ARABA", "ARMUT", "ASKER", "ASLAN", "AYRAN",
    "BADEM", "BAHAR", "BALIK", "BALTA", "BEBEK",
    "BESTE", "BEYAZ", "BUHAR", "BULUT", "BURUN",
    "BUZLU", "CADDE", "CEKET", "CEZVE", "DALGA",
    "DAMAR", "DAVUL", "DOLAP", "DOLMA", "DUMAN",
    "DUVAR", "EKMEK", "ERKEK", "ESNAF", "FENER",
    "GENEL", "HABER", "HALAT", "HALKA", "HAMUR",
    "HAVLU", "HAYAT", "HELVA", "HOROZ", "HURMA",
    "HUZUR", "IRMAK", "ISLAK", "KABAK", "KADIN",
    "KAFES", "KAHVE", "KALEM", "KALIN", "KANAT",
    "KANUN", "KARAR", "KASAP", "KAVUN", "KAZAK",
    "KAZAN", "KEMER", "KONUK", "KORKU", "KOYUN",
    "KULAK", "KUMRU", "KURAL", "LAMBA", "LOKUM",
    "MAKAS", "MANAV", "MARTI", "MARUL", "MASAL",
    "MASKE", "MELEK", "MEMUR", "MERAK", "MEYVE",
    "MOTOR", "MUTLU", "NEFES", "NOHUT", "NOKTA",
    "ORMAN", "ORTAK", "PAKET", "PALTO", "PAMUK",
    "PANDA", "PASTA", "PAZAR", "PEMBE", "PERDE",
    "POSTA", "RADYO", "RAHAT", "RAKAM", "RAPOR",
    "RENDE", "ROBOT", "ROKET", "ROMAN", "SABAH",
    "SABIR", "SABUN", "SAHNE", "SAKAL", "SALON",
    "SAMAN", "SANAT", "SARAY", "SARMA", "SAYFA",
    "SAYGI", "SEBZE", "SEHPA", "SELAM", "SEPET",
    "SICAK", "SIFIR", "SINAV", "SINIF", "SINIR",
    "SOFRA", "SOKAK", "SOLUK", "SORGU", "SORUN",
    "SUBAY", "SUCUK", "SUSAM", "TABAK", "TABLO",
    "TAHTA", "TAMAM", "TARAK", "TARLA", "TATLI",
    "TAVAN", "TAVUK", "TEKNE", "TEMEL", "TERAS",
    "TEYZE", "TOHUM", "TOPLU", "TORBA", "TORUN",
    "TURNA", "TURTA", "TUZAK", "TUZLU", "UZMAN",
    "VAGON", "VAPUR", "VATAN", "YABAN", "YAKIT",
    "YALAN", "YANIT", "YARIN", "YASAK", "YASAL",
    "YATAK", "YAVRU", "YAYLA", "YAZAR", "YEDEK",
    "YELEK", "YEMEK", "YILAN", "YOLCU", "YONCA",
    "YORUM", "YOSUN", "YUFKA", "YULAF", "YUNUS",
    "ZAFER", "ZAMAN", "ZEBRA", "ZORLU", "ZURNA"
};

#define WORD_COUNT ((uint32_t)(sizeof(WORDS) / sizeof(WORDS[0])))

#endif
