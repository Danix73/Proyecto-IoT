let data = msg.payload;
if (typeof data === "string") {
    try {
        data = JSON.parse(data);
    } catch (e) {
        node.warn("Payload no es JSON válido");
        return null;
    }
}
//Ignorar mensajes no relevantes
if (data.status) {
    return null;
}
if (data.temperature === undefined || data.humidity === undefined || data.pressure === undefined || data.noise === undefined) {
    node.warn("Faltan campos en el mensaje o no se incluye el ruido");
    return null;
}
msg.topic = `
INSERT INTO sensor_data (temperature, humidity, pressure, noise)
VALUES (?, ?, ?, ?)
`;
// Parseamos a numero
msg.payload = [
    Number(data.temperature),
    Number(data.humidity),
    Number(data.pressure),
    Number(data.noise)
];

return msg;
