const MQTT_HOST = "wss://broker.emqx.io:8084/mqtt";
const MQTT_TOPIC =
  "upstartinterns/task04/envmonitor/esp32capstone7f3a9c/data";

const temperatureEl = document.getElementById("temperature");
const humidityEl = document.getElementById("humidity");
const lightEl = document.getElementById("light");
const ledEl = document.getElementById("led");
const statusEl = document.getElementById("status");

const chartCanvas = document.getElementById("sensorChart");

const chart = new Chart(chartCanvas, {
  type: "line",
  data: {
    labels: [],
    datasets: [
      {
        label: "Temperature (°C)",
        data: [],
        borderWidth: 2,
        tension: 0.3
      },
      {
        label: "Humidity (%)",
        data: [],
        borderWidth: 2,
        tension: 0.3
      }
    ]
  },
  options: {
    responsive: true,
    maintainAspectRatio: true
  }
});

const client = mqtt.connect(MQTT_HOST);

client.on("connect", () => {
  statusEl.textContent = "Connected to MQTT";
  client.subscribe(MQTT_TOPIC);
});

client.on("reconnect", () => {
  statusEl.textContent = "Reconnecting...";
});

client.on("error", (error) => {
  statusEl.textContent = "Connection error";
  console.error(error);
});

client.on("message", (topic, message) => {
  try {
    const data = JSON.parse(message.toString());

    temperatureEl.textContent =
      Number(data.temperature_c).toFixed(1) + " °C";

    humidityEl.textContent =
      Number(data.humidity_pct).toFixed(1) + " %";

    lightEl.textContent =
      data.light_pct + " %";

    ledEl.textContent = data.led;

    const time = new Date().toLocaleTimeString();

    chart.data.labels.push(time);
    chart.data.datasets[0].data.push(data.temperature_c);
    chart.data.datasets[1].data.push(data.humidity_pct);

    if (chart.data.labels.length > 20) {
      chart.data.labels.shift();
      chart.data.datasets.forEach(dataset => {
        dataset.data.shift();
      });
    }

    chart.update();
  } catch (error) {
    console.error("Invalid MQTT data:", error);
  }
});
