
// // // // // // // // // // // // // // // // // // // // // // // //
// LEDS FEEDBACK
// // // // // // // // // // // // // // // // // // // // // // // //
void LedsFeedback(int tempoLigado, int tempoDesligado, int vezes) {
  if (!GiveLedsFeedback) return;  // Se a flag estiver desligada, não faz nada

  int tempoAtual = LedsFeedback_state ? tempoDesligado : tempoLigado;

  if (LedsFeedback_Chrono.hasPassed(tempoAtual)) {
    if (LedsFeedback_counter < vezes) {
      LedsFeedback_state = !LedsFeedback_state;  // Alterna estado ON/OFF
      LedsFeedback_counter++;

      if (!LedsFeedback_sequence) {
        // Acende/Apaga todos os LEDs ao mesmo tempo
        for (int i = 0; i < TOTAL_LEDS; i++) {
          pixels.setPixelColor(i, LedsFeedback_state ? pixels.Color(255, 255, 255) : pixels.Color(0, 0, 0));
        }
        pixels.show();
      } else {
        // Acende um LED de cada vez em sequência
        // Apaga todos os LEDs primeiro
        pixels.clear();

        //if (DEBUG) Serial.print(CurrentLed+"  "+String(LedsFeedback_counter));
        pixels.setPixelColor(CurrentLed, pixels.Color(255, 255, 255));  // Acende LED atual


        CurrentLed++;  // Avança para o próximo LED
        if (CurrentLed >= TOTAL_LEDS) {
          CurrentLed = 0;  // Reinicia sequência
        }
      }
      pixels.show();
    } else {
      GiveLedsFeedback = false;  // Para a execução após o número de vezes desejado
      CurrentLed = 0;
      period_is_valid_previous = !period_is_valid_previous;  // necessário para voltar a mostrar Free / Reserved state
      LedsFeedback_counter = 0;
      return;
    }

    LedsFeedback_Chrono.restart();  // Reinicia o timer
  }
}



// // // // // // // // // // // // // // // // // // // // // // // //
// LEDs UPDATE
// // // // // // // // // // // // // // // // // // // // // // // //
/**/
// esta funcao é chamada sempre no loop e verifica se houve alteracao no "period_is_valid"
void Leds_Update() {
  int middle = TOTAL_LEDS / 2;  // Para 7 LEDs, middle será 3

  if (period_is_valid_previous != period_is_valid) {
    period_is_valid_previous = period_is_valid;

    if (period_is_valid) {
      // Acende os 3 primeiros LEDs (índices 0, 1, 2)
      for (int i = 0; i < middle; i++) {
        pixels.setPixelColor(i, pixels.Color(LedsBrightness, LedsBrightness, LedsBrightness));
      }
      // Apaga os LEDs após o LED do meio (índices 4, 5, 6)
      for (int i = middle + 1; i < TOTAL_LEDS; i++) {
        pixels.setPixelColor(i, pixels.Color(0, 0, 0));
      }
    } else {
      // Apaga os 3 primeiros LEDs
      for (int i = 0; i < middle; i++) {
        pixels.setPixelColor(i, pixels.Color(0, 0, 0));
      }
      // Acende os 3 últimos LEDs (índices 4, 5, 6)
      for (int i = middle + 1; i < TOTAL_LEDS; i++) {
        pixels.setPixelColor(i, pixels.Color(LedsBrightness, LedsBrightness, LedsBrightness));
      }
    }
  }
  pixels.show();
}
/**/

// feito para ser chamado uma unica vez sem estar no loop
void Leds_Update_Single() {
  int middle = TOTAL_LEDS / 2;  // Para 7 LEDs, middle será 3

  // Garante que o LED do meio esteja sempre apagado
  pixels.setPixelColor(middle, pixels.Color(0, 0, 0));

  if (period_is_valid) {
    // Acende os 3 primeiros LEDs (índices 0, 1, 2)
    for (int i = 0; i < middle; i++) {
      pixels.setPixelColor(i, pixels.Color(LedsBrightness, LedsBrightness, LedsBrightness));
    }
    // Apaga os LEDs após o LED do meio (índices 4, 5, 6)
    for (int i = middle + 1; i < TOTAL_LEDS; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));
    }
  } else {
    // Apaga os 3 primeiros LEDs
    for (int i = 0; i < middle; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));
    }
    // Acende os 3 últimos LEDs (índices 4, 5, 6)
    for (int i = middle + 1; i < TOTAL_LEDS; i++) {
      pixels.setPixelColor(i, pixels.Color(LedsBrightness, LedsBrightness, LedsBrightness));
    }
  }
  pixels.show();
}


// // // // // // // // // // // // // // // // // // // // // // // //
// LEDs SETUP ANIM
// // // // // // // // // // // // // // // // // // // // // // // //

void LedsSetupAnimation() {
  for (int i = 0; i < 5; i++) {

    for (int i = 0; i < TOTAL_LEDS; i++) {
      pixels.setPixelColor(i, pixels.Color(LedsBrightness, LedsBrightness, LedsBrightness));
    }
    delay(50);
    pixels.show();

    for (int i = 0; i < TOTAL_LEDS; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));
    }
    delay(50);
    pixels.show();
  }
}




void LedsLoadFuncions(int step) {
  int middle = TOTAL_LEDS / 2;

  for (int i = 0; i < step; i++) {
    pixels.setPixelColor(i, pixels.Color(LedsBrightness, LedsBrightness, LedsBrightness));
    //pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    pixels.setPixelColor(middle, pixels.Color(0, 0, 0));
    pixels.show();
  }
}