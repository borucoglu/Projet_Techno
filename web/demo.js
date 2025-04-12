const canvas = document.getElementById('mycanvas');
const ctx = canvas.getContext('2d');


function createInitialPieces(gridSize) {
    const pieces = Array(gridSize).fill().map(() => Array(gridSize).fill(null));
    pieces[0][0] = 'endpoint';
    pieces[0][1] = 'cross';
    pieces[0][2] = 'segment';
    return pieces;
}

function loadImages(callback) {
    const imagePaths = [
        { name: 'corner', src: 'images/corner.png' },
        { name: 'segment', src: 'images/segment.png' },
        { name: 'tee', src: 'images/tee.png' },
        { name: 'cross', src: 'images/cross.png' },
        { name: 'endpoint', src: 'images/endpoint.png' },
    ];

    const images = {};
    let loaded = 0;

    for (let i = 0; i < imagePaths.length; i++) {
        const img = imagePaths[i];
        const image = new Image();
        image.onload = () => {
            loaded++;
            if (loaded === imagePaths.length) {
                callback(images);
            }
        };
        image.src = img.src;
        images[img.name] = image;
    }
}


function drawGrid(ctx, gridSize, cellSize, pieces, images) {
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    for (let row = 0; row < gridSize; row++) {
        for (let col = 0; col < gridSize; col++) {
            ctx.fillStyle = (row + col) % 2 === 0 ? '#f0d9b5' : '#b58863';
            ctx.fillRect(col * cellSize, row * cellSize, cellSize, cellSize);

            const piece = pieces[row][col];
            if (piece && images[piece]) {
                ctx.drawImage(images[piece], col * cellSize, row * cellSize, cellSize, cellSize);
            }
        }
    }
}


function start() {
    const gridSize = 8;
    const cellSize = canvas.width / gridSize;
    const pieces = createInitialPieces(gridSize);

    loadImages(images => {
        drawGrid(ctx, gridSize, cellSize, pieces, images);
    });
}


window.onload = start;
