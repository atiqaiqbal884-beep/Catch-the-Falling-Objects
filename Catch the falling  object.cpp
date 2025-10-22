const canvas = document.getElementById('gameCanvas');
const ctx = canvas.getContext('2d');

const basketWidth = 100;
const basketHeight = 20;
let basketX = (canvas.width - basketWidth) / 2;
let score = 0;

const objectRadius = 15;
let objectX = Math.random() * (canvas.width - objectRadius * 2) + objectRadius;
let objectY = 0;
let objectSpeed = 2;

document.addEventListener('mousemove', (e) => {
  const rect = canvas.getBoundingClientRect();
  basketX = e.clientX - rect.left - basketWidth / 2;
});

function drawBasket() {
  ctx.fillStyle = '#000000';
  ctx.fillRect(basketX, canvas.height - basketHeight - 10, basketWidth, basketHeight);
}

function drawObject() {
  ctx.beginPath();
  ctx.arc(objectX, objectY, objectRadius, 0, Math.PI * 2);
  ctx.fillStyle = '#ff0000';
  ctx.fill();
  ctx.closePath();
}

function update() {
  objectY += objectSpeed;

  if (objectY + objectRadius > canvas.height - basketHeight - 10 &&
      objectX > basketX && objectX < basketX + basketWidth) {
    score++;
    document.getElementById('score').textContent = score;
    resetObject();
    objectSpeed += 0.5;
  }

  if (objectY > canvas.height) {
    alert('Game Over! Your score: ' + score);
    document.location.reload();
  }
}

function resetObject() {
  objectX = Math.random() * (canvas.width - objectRadius * 2) + objectRadius;
  objectY = 0;
}

function draw() {
  ctx.clearRect(0, 0, canvas.width, canvas.height);
  drawBasket();
  drawObject();
  update();
  requestAnimationFrame(draw);
}

draw();
