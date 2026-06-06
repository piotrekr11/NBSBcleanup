# KK1 – System przesyłania telekomend sterujących działaniem nano-satelity

## Polecenie projektowe

Celem projektu jest opracowanie systemu przesyłania telekomend sterujących do małego satelity
w oparciu o jednokierunkową transmisję sygnału ze stacji naziemnej (nadajnik systemu) do
satelity (odbiornik systemu).

System powinien spełniać następujące wymagania:

- możliwość przesłania co najmniej 255 różnych telekomend
- każda komenda oznaczona flagą wykonania natychmiastowego lub o podanym czasie
- każdy blok danych w kanale radiowym zawiera informację o dokładnie jednej telekomendzie
- bloki danych zabezpieczone przed błędami (BCH/Hamming, CRC, powtarzanie N-krotne)
- ochrona przed nieuprawnionym podglądem treści (szyfrowanie)
- odporność na ingerencję osób nieuprawnionych (ochrona przed replay attack)

---

## Wnioski projektowe

### Jednokierunkowość transmisji

System pracuje w trybie simplex – nadajnik wysyła, odbiornik odbiera, brak potwierdzeń (ACK/NACK).
Implikacje:

- brak możliwości żądania retransmisji przez odbiornik
- odbiornik musi samodzielnie wykrywać i odrzucać błędne ramki
- szyfrowanie i autentykacja muszą być bezstanowe (brak handshake'u kryptograficznego)
- niezawodność zapewniana przez korekcję błędów i powtarzanie N-krotne po stronie nadajnika

### Pole CMD

1 bajt (8 bitów) = 256 wartości. Wartość `0x00` zarezerwowana jako NOP, pozostaje 255 aktywnych
telekomend. Spełnia wymaganie minimalne.

### Pole TIME

32 bity = 4 bajty, struktura:

- bit 31: flaga `IMMEDIATE` (0) / `SCHEDULED` (1)
- bit 30: zarezerwowany
- bity 29–20: WN – numer tygodnia GPS (10 bitów)
- bity 19–0: TOW – czas od początku tygodnia GPS w sekundach (20 bitów, rozdzielczość 1s)

### Pole SEQ

Monotoniczny licznik sekwencji, 2 bajty (65535 unikalnych wartości). Inkrementowany przy każdej
wysłanej ramce. Odbiornik zapamiętuje ostatnią odebraną wartość i odrzuca ramki z `SEQ <=`
ostatniemu zapamiętanemu. Ochrona przed replay attack.

W aktualnym planie nadajnika `SEQ` jest polem jawnym ramki, umieszczonym bezpośrednio po
preambule. Nie wchodzi do payloadu kodowanego Hammingiem, ponieważ pełni również rolę
identyfikatora ramki i materiału do budowy IV/nonce szyfrowania. Integralność `SEQ` jest chroniona
przez HMAC liczony nad `SEQ + ciphertext` oraz przez CRC ramki.

### Pole RPT

1 bajt podzielony na dwa pola 4-bitowe:

- `RPT_IDX` (bity 7–4): numer aktualnej kopii (0-based)
- `RPT_TOT` (bity 3–0): łączna liczba kopii N

Umożliwia odbiornikowi zbieranie N kopii tej samej ramki i wykonanie majority voting.
Funkcja powtarzania może być włączana i wyłączana (`RPT_TOT = 1` oznacza brak powtarzania).

### Kodowanie kanałowe – Hamming(8,4)

Do każdych 4 bitów danych dodawane są 4 bity parzystości → każdy bajt payloadu rozszerza się
do 2 bajtów. Aktualny payload telekomendy ma 6 bajtów (`CMD + TIME + RPT`), więc po kodowaniu
Hammingiem powstaje blok 12 bajtów. Umożliwia korekcję 1 błędu i detekcję 2 błędów na każde
4 bity danych. Rozmiar wyrównany do bajtów, łatwy parsing w C.

### Szyfrowanie – AES-CTR

Symetryczne szyfrowanie strumieniowe w trybie AES-CTR z kluczem AES-128 wgranym przed misją do
nadajnika i odbiornika. Szyfrowany jest blok po kodowaniu Hammingiem (12 bajtów). AES-CTR nie
zwiększa rozmiaru danych. Tryb bezstanowy – IV/nonce jest deterministycznie budowany z pola
`SEQ`, które jest jawne w ramce.

### Autentykacja – HMAC-SHA256

Aktualny plan nadajnika używa skróconego HMAC-SHA256 o długości 12 bajtów, liczonego nad
`SEQ + zaszyfrowany blok Hamminga`. Chroni to zarówno zaszyfrowany payload telekomendy, jak i
jawne pole `SEQ` wykorzystywane do ochrony przed replay attack. CRC samodzielnie nie chroni
przed aktywnym atakującym (poprawne CRC można wyliczyć dla zmodyfikowanej ramki).

Kolejność operacji (encrypt-then-MAC):

1. Serializacja payloadu telekomendy (`CMD + TIME + RPT`, 6 B)
2. Kodowanie Hammingiem (6 B → 12 B)
3. Szyfrowanie AES-CTR bloku Hamminga (12 B → 12 B)
4. Obliczenie HMAC-SHA256-96 nad `SEQ + ciphertext` (→ 12 B)
5. Obliczenie CRC-32 nad całością ramki bez pola CRC (→ 4 B)

### Zabezpieczenie CRC-32

4 bajty, liczone nad całą ramką od preambuły do HMAC włącznie, ale bez samego pola CRC. Wykrywa
przypadkowe błędy transmisji zanim odbiornik przystąpi do weryfikacji HMAC i deszyfrowania.

---

## Struktura ramki

| PREAMBUŁA / SYNC | SEQ        | HAMMING(payload) | HMAC                  | CRC          | DOPEŁNIENIE RADIOWE |
| ---------------- | ---------- | ---------------- | --------------------- | ------------ | ------------------- |
| 2 B              | 2 B        | 12 B             | 12 B                  | 4 B          | 18 B                |
| `0xAA55`         | jawne      | zaszyfrowane     | nad `SEQ+ciphertext`  | nad ramką    | zera                |

**Łączny rozmiar logicznej części ramki: 2 + 2 + 12 + 12 + 4 = 32 B.**

**Łączny rozmiar bufora wysyłanego przez radio: 50 B** – logiczna ramka 32 B jest dopełniana
zerami do stałej długości radiowej 50 B.

Payload przed Hammingiem ma 6 B:

| CMD | TIME | RPT |
| --- | ---- | --- |
| 1 B | 4 B  | 1 B |

> Uwaga: `SEQ` nie jest częścią payloadu Hamminga. Jest jawne, znajduje się zaraz po preambule
> `0xAA55`, służy do numeracji ramek i budowy IV/nonce szyfrowania, a jego integralność jest
> chroniona przez HMAC oraz CRC.

---

## Zadania do realizacji

### 1. Definicja telekomend (`cmd.h`)

- [ ] zdefiniować enum/makra dla 255 telekomend (`CMD_NOP = 0x00`, kolejne od `0x01`)
- [ ] zdefiniować strukturę `telecommand_t` zawierającą CMD, TIME, RPT; SEQ jest polem ramki dodawanym przez nadajnik

### 2. Formowanie pola TIME (`time.h`)

- [ ] funkcja pobierająca aktualny czas GPS (WN + TOW)
- [ ] funkcja pakująca flagę IMMEDIATE/SCHEDULED + WN + TOW do 32-bitowego słowa
- [ ] funkcja rozpakowująca pole TIME po stronie odbiornika

### 3. Zarządzanie licznikiem SEQ (`seq.h`)

- [ ] globalny licznik sekwencji po stronie nadajnika (persist między sesjami – zapis do pliku/EEPROM)
- [ ] funkcja inkrementacji i odczytu licznika
- [ ] po stronie odbiornika: funkcja walidacji SEQ (odrzucenie ramki jeśli `SEQ <= last_seq`)

### 4. Kodowanie Hamminga(8,4) (`hamming.h`)

- [ ] funkcja `hamming_encode(uint8_t nibble) -> uint8_t` dla pojedynczego nibble
- [ ] funkcja `hamming_decode(uint8_t byte) -> uint8_t` z korekcją 1 błędu
- [ ] funkcja kodowania całego payloadu (6 B → 12 B)
- [ ] funkcja dekodowania całego bloku (12 B → 6 B)

### 5. Szyfrowanie AES-CTR (`crypto.h`)

- [ ] wczytanie/wgranie klucza AES-128 wspólnego dla nadajnika i odbiornika
- [ ] generowanie IV/nonce z jawnego pola SEQ
- [ ] funkcja `crypto_encrypt(payload, key, nonce) -> ciphertext`
- [ ] funkcja `crypto_decrypt(ciphertext, key, nonce) -> payload`

### 6. Autentykacja HMAC (`hmac.h`)

- [ ] funkcja `hmac_compute(data, key) -> uint8_t[12]` (skrócony HMAC-SHA256-96)
- [ ] funkcja `hmac_verify(data, key, expected_hmac) -> bool`

### 7. CRC-32 (`crc.h`)

- [ ] implementacja CRC-32 (polynomial `0x04C11DB7` lub `0xEDB88320` reflected)
- [ ] funkcja `crc32_compute(data, len) -> uint32_t`
- [ ] funkcja `crc32_verify(data, len, expected_crc) -> bool`

### 8. Formowanie ramki – nadajnik (`frame_former.h`)

- [ ] funkcja `frame_build(telecommand_t cmd) -> uint8_t[50]`
  - składa payload
  - koduje Hammingiem
  - szyfruje AES-CTR
  - oblicza HMAC
  - oblicza CRC
  - dołącza preambuły

### 9. Parsowanie ramki – odbiornik (`frame_parser.h`)

- [ ] funkcja `frame_parse(uint8_t[50]) -> telecommand_t`
  - weryfikacja preambuły
  - weryfikacja CRC
  - weryfikacja HMAC
  - deszyfrowanie AES-CTR
  - dekodowanie Hamminga z korekcją błędów
  - walidacja SEQ
  - rozpakowywanie pól CMD, TIME, RPT

### 10. Logika powtarzania N-krotnego (`repeat.h`)

- [ ] po stronie nadajnika: funkcja wysyłająca ramkę N razy z ustawionym RPT_IDX/RPT_TOT
- [ ] po stronie odbiornika: bufor N kopii tej samej komendy (identyfikacja po CMD+SEQ)
- [ ] funkcja majority voting dla N kopii

### 11. Scheduler telekomend (`scheduler.h`)

- [ ] kolejka komend z flagą IMMEDIATE/SCHEDULED
- [ ] dla IMMEDIATE: natychmiastowe przekazanie do wykonania
- [ ] dla SCHEDULED: porównanie TIME z aktualnym GPS, wykonanie gdy czas nadejdzie
