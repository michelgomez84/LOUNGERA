/*
Lista de nodes:
51554461
64701011

64632133
51691085

{
  "state": {
    "reported": {
      "lockerStatus": "locked"
      }
  }
}

{
  "state": {
    "desired": {
      "lockerStatus": "unlocked"
      }
  }
}

{
  "state": {
    "desired": {
      "lockerStatus": "locked",
      "code": {
        "pin": "1111",
        "validUntil": "2025-02-18T01:00:01.000Z"
      }
    }
  }
}

{
  "state": {
    "desired": {
      "code": {
        "pin": "2222"
        }
    },
    "reported": {
      "code": {
        "pin": "unknown"
      }
    }
  }
}

Para limpar o Shadow

publicar em 
$aws/things/110387937/shadow/update
$aws/things/64701011/shadow/update

{
  "state": {
    "desired": null,
    "reported": null
  }
}


{
  "state": {
    "desired": {
      "lockerStatus": "locked",
      "code": {
        "pin": "007",
        "validUntil": "2024-12-23T20:00:00.000Z"
      },
      "batteryLevel": "75",
      "wristbandStatus": "inside"
    },
    "reported": {
      "lockerStatus": "locked",
      "code": {
        "pin": "007",
        "validUntil": "2024-12-23T20:00:00.000Z"
      },
      "batteryLevel": "75",
      "wristbandStatus": "inside"
    }
  }
}
*/

/*
// JSON beautifier
https://jsonbeautifier.org/

Developers Guide
https://docs.aws.amazon.com/iot/latest/developerguide/device-shadow-mqtt.html

Some forum posts
https://forum.arduino.cc/t/esp32-with-aws-shadows-only-recieveing-response-from-shadow-get-after-spamming/1046150


No AWS Console

Para "subscrever" mensagens Shadow vindas do ESP

Subscribe to a topic:

Get updates
$aws/things/esp32_shadow/shadow/get

Updates
$aws/things/esp32_shadow/shadow/update

Accepted
$aws/things/esp32_shadow/shadow/update/accepted

Rejected:
$aws/things/esp32_shadow/shadow/update/rejected

click Subscribe

// // // // // // // // // // // // // // // // // // // 
// // // // // // // // // // // // // // // // // // // 
// // // // // // // // // // // // // // // // // // // 

Para limpar o Shadow

publicar em 
$aws/things/SEU_THING/shadow/update


{
  "state": {
    "desired": null,
    "reported": null
  }
}

// // // // // // // // // // // // // // // // // // // 
// // // // // // // // // // // // // // // // // // // 
// // // // // // // // // // // // // // // // // // // 

Para Publicar mensagens Shadow para o ESP

Lista de nodes:
51554461
64701011

64632133
51691085

Publish to a topic:

$aws/things/esp32_shadow/shadow/update

No campo de mensagem:

{
  "state": {
    "desired": {
      "date": "2025-01-15",
      "pincode": 1234
    }
  }
}

{
  "state": {
    "device": {
      "64701011": {
        "booked": true
      }
    }
  }
}


{
  "state": {
    "desired": {
      "led": true
    }
  }
}

{
  "state": {
    "desired": {
      "r": true,
      "g": true,
      "b": true
    }
  }
}

// // // // // // // // // // // // // // // // // // // 
// // // // // // // // // // // // // // // // // // // 
// // // // // // // // // // // // // // // // // // // 

Para obter o estado do Shadow

get: Pedido feito pelo dispositivo para obter o estado do Shadow.
get/accepted: Resposta da AWS com o estado completo do Shadow.
Porquê Importante?
Permite sincronizar o estado entre a aplicação na AWS e o dispositivo.
Garante que o dispositivo inicia com o estado correto, mesmo após uma falha de energia ou reinício.

Fluxo:
Pedido (get):

Quando um dispositivo publica uma mensagem (normalmente {}) no tópico 
$aws/things/<THING_NAME>/shadow/get, ele está a pedir o estado atual completo do Shadow.

Resposta (get/accepted):
A AWS IoT Core responde com o estado atual do Shadow no tópico 
$aws/things/<THING_NAME>/shadow/get/accepted.

O Que Contém a Resposta:
A mensagem de resposta contém um objeto JSON com o estado atual do Shadow:

state.desired: O estado que a aplicação quer que o dispositivo tenha.
state.reported: O estado atual que o dispositivo comunicou.
metadata: Informações sobre quando cada valor foi alterado.
version: Um número que aumenta cada vez que o Shadow é alterado.

*/