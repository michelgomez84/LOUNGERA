// OTA credentials
const char* version_url = "version.txt URL";
const char* firmware_url = "binary file URL";

const char* GITHUB_TOKEN = "git token";

// Definições do Wi-Fi
/**/
String STA_ssid = "ssid";
String STA_password = "passw";

String AP_ssid = "LoungeraAP";         // SSID do Ponto de Acesso (AP)
String AP_password = "loungera123";     // Password do AP (mínimo 8 caracteres)

WiFiClientSecure net;
PubSubClient client(net);


// DO CLIENTE LOUNGERA
/**/
// Configurações do AWS IoT
const char* aws_endpoint = "aws endpoint";
const int aws_port = 8883;  // Porta MQTT com TLS

// Certificados e Chaves Root CA1
const char* ca_cert = R"EOF(
-----BEGIN CERTIFICATE-----
-----END CERTIFICATE-----
)EOF";

// Device Certificate
const char* client_cert = R"KEY(
-----BEGIN CERTIFICATE-----
-----END CERTIFICATE-----
)KEY";

const char* private_key = R"KEY(
-----BEGIN RSA PRIVATE KEY-----
-----END RSA PRIVATE KEY-----
)KEY";



/*
// ESTES SÃO OS MEUS

/*
// Configurações do AWS IoT
const char* aws_endpoint = "aws endpoint";
const int aws_port = 8883;  // Porta MQTT com TLS

// Certificados e Chaves Root CA1
const char* ca_cert = R"EOF(
-----BEGIN CERTIFICATE-----
-----END CERTIFICATE-----
)EOF";

// Device Certificate
const char* client_cert = R"KEY(
-----BEGIN CERTIFICATE-----
-----END CERTIFICATE-----
)KEY";

const char* private_key = R"KEY(
-----BEGIN RSA PRIVATE KEY-----
-----END RSA PRIVATE KEY-----
)KEY";
/**/