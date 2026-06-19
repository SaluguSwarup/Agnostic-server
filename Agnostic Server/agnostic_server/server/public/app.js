let birds = [];

class Bird
{
    constructor()
    {
        this.x = random(windowWidth);
        this.y = random(windowHeight);

        this.vx = random(-2, 2);
        this.vy = random(-2, 2);

        this.scatterTimer = 0;

        this.orbitAngle = random(TWO_PI);
        this.orbitRadius = random(80, 180);

        let sizes =
        [
            1,1,1,1,1,1,1,
            2,2,2,
            3,3,
            4
        ];

        this.size = random(sizes);

        this.wiggleAngle = random(TWO_PI);
        this.wiggleSpeed = random(0.03, 0.08);
        this.wiggleAmount = random(0.1, 0.4);

        this.flapOffset = random(TWO_PI);
    }

    update()
    {
        let orbitStrength = 0.18;

        if(this.scatterTimer > 0)
        {
            this.scatterTimer--;

            orbitStrength = map(
                this.scatterTimer,
                180,
                0,
                0.01,
                0.18
            );
        }

        this.wiggleAngle += this.wiggleSpeed;

        this.orbitAngle +=
            0.003 +
            sin(this.wiggleAngle) * 0.002;

        let dynamicRadius =
            this.orbitRadius +
            sin(this.wiggleAngle * 0.8) * 30;

        let targetX =
            mouseX +
            cos(this.orbitAngle) *
            dynamicRadius;

        let targetY =
            mouseY +
            sin(this.orbitAngle) *
            dynamicRadius;

        let dx = targetX - this.x;
        let dy = targetY - this.y;

        let dist =
            sqrt(dx * dx + dy * dy) + 1;

        dx /= dist;
        dy /= dist;

        let wiggleX =
            cos(this.wiggleAngle * 1.7) *
            this.wiggleAmount;

        let wiggleY =
            sin(this.wiggleAngle * 2.3) *
            this.wiggleAmount;

        this.vx += dx * orbitStrength;
        this.vy += dy * orbitStrength;

        this.vx += wiggleX;
        this.vy += wiggleY;

        this.vx *= 0.97;
        this.vy *= 0.97;

        this.x += this.vx;
        this.y += this.vy;
    }

    draw()
    {
        let angle =
            atan2(
                this.vy,
                this.vx
            );

        let wing =
            8 * this.size +
            sin(
                frameCount * 0.4 +
                this.flapOffset
            ) *
            4 *
            this.size;

        push();

        translate(
            this.x,
            this.y
        );

        rotate(angle);

        stroke(
            255,
            170,
            210,
            170
        );

        strokeWeight(
            max(
                1,
                this.size
            )
        );

        noFill();

        line(
            0,
            0,
            -wing,
            -wing * 0.6
        );

        line(
            0,
            0,
            -wing,
            wing * 0.6
        );

        pop();
    }

    explode()
    {
        this.vx += random(-18, 18);
        this.vy += random(-18, 18);

        this.scatterTimer = 180;
    }
}

function setup()
{
    createCanvas(
        windowWidth,
        windowHeight
    );

    for(let i = 0; i < 75; i++)
    {
        birds.push(
            new Bird()
        );
    }
}

function draw()
{
    background(255);

    for(let bird of birds)
    {
        bird.update();
        bird.draw();
    }

    noStroke();

    fill(
        255,
        120,
        190,
        120
    );

    circle(
        mouseX,
        mouseY,
        16
    );

    fill(120);

    textSize(16);

}

function mousePressed()
{
    for(let bird of birds)
    {
        bird.explode();
    }
}

function windowResized()
{
    resizeCanvas(
        windowWidth,
        windowHeight
    );
}