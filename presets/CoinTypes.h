#ifndef COIN_TYPES_H
#define COIN_TYPES_H

enum CoinType {
  COIN_NONE = 0,
  COIN_10WON,
  COIN_50WON,
  COIN_100WON,
  COIN_500WON,
  COIN_UNKNOWN
};

inline const char* getCoinTypeName(CoinType coin) {
  switch (coin) {
    case COIN_10WON:   return "10 KRW";
    case COIN_50WON:   return "50 KRW";
    case COIN_100WON:  return "100 KRW";
    case COIN_500WON:  return "500 KRW";
    case COIN_UNKNOWN: return "Unknown Object/Coin";
    default:           return "None";
  }
}

#endif // COIN_TYPES_H
