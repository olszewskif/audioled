import {startPolling} from "./network.js";

const canvas = document.querySelector("canvas");
const ctx = canvas.getContext("2d");

const LED_COUNT = 32;
const MAX_SIZE = window.screen.width / LED_COUNT;
const LED_SIZE = 10;
const LED_DRAW_SIZE = Math.min(LED_SIZE, MAX_SIZE);
const LED_OFFSET = window.screen.width / (LED_COUNT * LED_DRAW_SIZE);

console.log(LED_DRAW_SIZE, LED_OFFSET);


const render = (data) => {
    for (let i = 0; i < LED_COUNT; ++i) {
        drawCircle(LED_OFFSET * i, 50, LED_DRAW_SIZE / 2, "red");
    }
}

const drawCircle = (x, y, r, color) => {
    ctx.beginPath();
    ctx.arc(x, y, r, 0, 2 * Math.PI);
    ctx.fillStyle = color;
    ctx.fill();
}

let latestData = null;
startPolling(s => { latestData = s; }, 20);

const frame = () => {
    if(latestData) render(latestData);
    requestAnimationFrame(frame);
}

requestAnimationFrame(frame);