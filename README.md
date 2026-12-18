_This project has been created as part of the 42 curriculum by syee and selow for cub3D_

# 1.0. Parsing the Configuration File

These flowcharts show how the configuration file, map, textures, and colors are parsed.

![Main parsing flow](readme_assets/main_flow.png)

![Map parsing flow](readme_assets/map_parsing_flow.png)

![Texture parsing flow](readme_assets/texture_parsing_flow.png)

# 1. How Do We Draw a Wall onto the Window?

To draw a wall onto the window, we use `putpixel()` to colour individual pixels.

However, before we can draw the wall, we need to determine its height on the screen.

Imagine the player is standing directly in front of a wall, looking straight at it. The player's eye level is aligned with the middle of the wall.

From this perspective, we can imagine two right-angled triangles:

- One triangle extends from the player's eye level to the top of the wall.
- The other triangle extends from the player's eye level to the bottom of the wall.

Using trigonometry, we can determine how tall the wall appears on the screen.

It is important to distinguish between the actual height of the wall in the game world and its projected height in pixels.

For example, we can define:
- Each map tile as 1 map unit wide and 1 map unit deep.
- Each wall as 1 map unit tall.

These are measurements in our game world, not pixel measurements. The number of pixels occupied by the wall is calculated during rendering.

![Drawing individual pixels in the window](readme_assets/putpixel.png)

# 2. How Do We Render the Wall Across the Window?

During the rendering process, we work from the left side of the window towards the right.

Instead of drawing the entire wall at once, we calculate and draw it one vertical strip at a time.

Each strip represents a small portion of the window.

For our example:

| Property | Value |
|---|---:|
| Window width | 100 pixels |
| Number of strips | 20 |
| Width of each strip | 5 pixels |

Calculation:

Strip width = Window width / Number of strips

Strip width = 100 / 20

Strip width = 5 pixels

As we process each strip, we determine how tall the wall should appear at that particular position and draw the corresponding pixels.

By repeating this process from left to right, we gradually construct the wall across the window.

![Window divided into vertical strips](readme_assets/window_strips.png)

![Horizontal rendering](readme_assets/horizontal_rendering.png)

# 3. How Do We Render Other Walls?

So far, we have only considered an example involving one wall directly in front of the player.

However, what happens when there are multiple walls spread throughout the map?

The good news is that we don't need an entirely different method.

We use the same logic. Each vertical strip of the window represents a different direction that the player can see.

We check what wall is encountered in that direction and render it accordingly.

This allows us to render multiple walls from different positions and distances within the same window.

# 4. Understanding the Field of View (FOV)

Now that we understand how to draw walls, we need to determine what part of the game world the player can actually see.

This is where the Field of View (FOV) comes in.

The FOV determines how wide the player's viewing area is.

For this example, we establish a horizontal FOV of 60 degrees.

The viewing angle is divided into two equal parts:

Half FOV = 60 / 2

Half FOV = 30 degrees

Therefore:
- Left boundary = -30 degrees.
- Right boundary = +30 degrees.

If we make the FOV narrower, we see a smaller portion of the world, making objects appear larger.

If we make the FOV wider, we see a larger portion of the world, making objects appear smaller.

Therefore, establishing the FOV is important because it determines the viewing boundaries of the camera and which parts of the world should be rendered.

![Field of view](readme_assets/FOV.png)

# 5. How Do We Determine What Is Inside the Field of View?

Now that we have established the horizontal FOV, how do we actually determine what the player sees within that viewing area?

During the rendering process, we divide the window into several vertical strips and process them from left to right.

Each strip corresponds to an imaginary line, known as a ray, which is cast from the player's position towards a particular direction within the established FOV.

For our example:

| Property | Value |
|---|---:|
| Horizontal FOV | 60 degrees |
| Number of strips | 20 |
| Angular width per strip | 3 degrees |

Calculation:

Angular width per strip = Horizontal FOV / Number of strips

Angular width per strip = 60 / 20

Angular width per strip = 3 degrees

If we cast one ray through the centre of each strip, the ray angles are:

- First strip: -28.5 degrees.
- Second strip: -25.5 degrees.
- Third strip: -22.5 degrees.
- ...
- Last strip: +28.5 degrees.

Each ray represents a different viewing direction.

![FOV boundaries and map coordinates](<readme_assets/FOV boundry.png>)

![Viewing angles for each player direction](readme_assets/map_angles.png)

The ray travels through the map until it encounters a wall. When it does, we record the intersection coordinates and calculate the distance between the player and the wall.

We repeat this process for every strip until we have determined what wall each strip should display.

## 5.1. Example: Finding a Wall Intersection

Let's use the following example:

| Property | Value |
|---|---:|
| Player X coordinate | 5 |
| Player Y coordinate | 5 |
| Player direction | North |
| Example ray angle | -30 degrees |
| Wall horizontal boundary | Y = 4 |

For simplicity, we will use the leftmost FOV boundary ray at -30 degrees for this calculation.

Since the player is facing North, the ray travels towards decreasing Y coordinates.

The ray is angled 30 degrees towards the left.

We know:
- Vertical movement = 1 map unit.
- Horizontal movement = unknown.
- Angle = 30 degrees.

Using the tangent ratio:

tan(angle) = Opposite / Adjacent

tan(30 degrees) = Horizontal movement / 1

Horizontal movement = tan(30 degrees) x 1

Horizontal movement = 0.577 map units

Since the ray travels towards the left, we subtract this from the player's X coordinate:

Intersection X = Player X - Horizontal movement

Intersection X = 5 - 0.577

Intersection X = 4.423

The intersection coordinate is therefore:

**(4.423, 4)**

We have now identified where the ray hits the wall.

## 5.2. Calculating the Ray Distance

Now that we know the horizontal and vertical movement, we can use Pythagoras' theorem to calculate the distance travelled by the ray.

Pythagoras' theorem:

Distance² = Horizontal movement² + Vertical movement²

Substituting our values:

Distance² = 0.577² + 1²

Distance² = 0.333 + 1

Distance² = 1.333

Distance = square root of 1.333

**Distance = approximately 1.155 map units**

This is the actual distance travelled along the angled ray.

We will use this information later when correcting the distance to prevent the fisheye effect.

## 5.3. How Do We Make Raycasting More Efficient Using DDA?

One problem with casting rays is that we need to determine whether each ray encounters a wall.

One way would be to move along the ray in small increments and continuously check whether the current position is inside a wall.

However, this can be inefficient because we might perform many checks on positions that are not important.

This is where DDA (Digital Differential Analyzer) comes in.

Instead of moving along the ray in tiny increments, DDA takes advantage of how our map is divided into grid cells.

It works by checking which grid boundary the ray will encounter next:

- A vertical grid boundary, when moving into the next column.
- A horizontal grid boundary, when moving into the next row.

DDA calculates the distance to both boundaries and moves towards whichever one is closer.

Once it enters the next grid cell, it checks whether that cell contains a wall.

If it does not, it repeats the process until it encounters a wall.

For our example, the player starts at (5,5) and casts a ray towards the northwest.

DDA checks the next horizontal and vertical grid boundaries and determines which one the ray reaches first.

The ray reaches the horizontal boundary at Y = 4 first, at the intersection (4.423, 4).

It then checks the grid cell entered by the ray to determine whether it contains a wall.

This makes the process more efficient because instead of checking every small position along the ray, we only check the grid cells that the ray actually passes through.

![Ray stepping through map grid cells](readme_assets/incremental_stepping.png)

# 6. How Do We Calculate the Vertical Projection of the Wall?

So far, we have focused on finding the wall's intersection coordinates and calculating its distance from the player.

However, we still need to determine how tall the wall should appear vertically on the screen.

To do this, we establish a Vertical Field of View (VFOV), just like we did with the horizontal FOV.

For this example, let's assume our vertical FOV is also 60 degrees.

Since the player's eye level is positioned at the centre of the screen, the vertical viewing angle is divided into two equal parts:

Half VFOV = 60 / 2

Half VFOV = 30 degrees

- Upper viewing boundary = +30 degrees.
- Lower viewing boundary = -30 degrees.

## 6.1. Calculating the Vertical Viewing Range

We can use the tangent ratio to determine the vertical distance between the centre of the viewing area and its upper boundary.

For our example:

| Property | Value |
|---|---:|
| Perpendicular distance | 1 map unit |
| Half of VFOV | 30 degrees |

Using tangent:

tan(angle) = Opposite / Adjacent

tan(30 degrees) = Opposite / 1

Opposite = tan(30 degrees) x 1

Opposite = 0.577 map units

This gives us the vertical distance from the centre to the upper boundary.

Because the viewing area is symmetrical, we multiply this by two:

Vertical viewing range = 0.577 x 2

**Vertical viewing range = 1.155 map units**

This means that at a perpendicular distance of 1 map unit, our camera can see a vertical range of approximately 1.155 map units.

## 6.2. Calculating the Projected Wall Height

We have already established that our wall is 1 map unit tall.

Now we compare its actual height against the vertical viewing range.

Wall proportion = Actual wall height / Vertical viewing range

Wall proportion = 1 / 1.155

Wall proportion = approximately 0.866

Our window is 100 pixels tall, so:

Projected wall height = Wall proportion x Screen height

Projected wall height = 0.866 x 100

**Projected wall height = approximately 86.6 pixels**

Therefore, our wall occupies approximately 86.6 pixels vertically on the screen.

![Vertical wall projection](readme_assets/vertical_rendering.png)

## 6.3. Determining the Top and Bottom Screen Positions

Since our window is 100 pixels tall, the centre of the screen is at pixel 50.

The projected wall height is approximately 86.6 pixels.

Assuming the player is looking straight ahead and the wall is centred around eye level, we divide the projected height by two:

Half wall height = 86.6 / 2

Half wall height = 43.3 pixels

Top position = Screen centre - Half wall height

Top position = 50 - 43.3

**Top position = 6.7**

Bottom position = Screen centre + Half wall height

Bottom position = 50 + 43.3

**Bottom position = 93.3**

Our results:

| Property | Screen Position |
|---|---:|
| Screen centre | 50 |
| Top of wall | 6.7 |
| Bottom of wall | 93.3 |
| Projected wall height | 86.6 pixels |

We can now draw the wall between pixel 6.7 and pixel 93.3.

![Horizontal rendering across the window](readme_assets/horizontal_rendering.png)

# 7. How Do We Prevent the Fisheye Effect?

There is one more problem we need to consider.

When casting rays across the horizontal FOV, each ray travels in a different direction.

For example, the ray in the middle travels directly forward, while the rays towards the left and right travel at angles.

Because of this, the angled rays travel a longer distance to reach the same flat wall compared to the middle ray.

If we use these raw ray distances directly to calculate the wall height, the wall will appear distorted. This is known as the fisheye effect.

To prevent this, we need to correct the distance for each strip.

Think of it as giving every strip its own corrected depth measurement.

Rather than measuring the full angled distance travelled by its ray, we calculate how far the wall is along the player's forward viewing direction.

We do this by multiplying the ray distance by the cosine of the angle between the ray and the player's forward direction.

Formula:

Perpendicular distance = Ray distance x cos(angle)

Using our example:

Perpendicular distance = 1.155 x cos(30 degrees)

Perpendicular distance = 1.155 x 0.866

**Perpendicular distance = approximately 1 map unit**

This gives us the perpendicular distance of 1 map unit.

We use this corrected distance when calculating the wall height, ensuring that a flat wall appears at a consistent height across the screen.

![Fisheye distortion across the screen](readme_assets/fisheye_effect.png)

![Perpendicular distance correction to fix fisheye distortion](readme_assets/fisheye_effect_fix.png)

# 8. How Do We Apply Textures onto the Wall?

Now that we know where the wall starts and ends on the screen, we need to determine how to apply its texture.

In other words, we know which pixels should be occupied by the wall, but how do we know which part of the texture image should be drawn onto those pixels?

To do this, we need to determine the texture coordinates.

For our example, let's assume the wall uses a texture image measuring 64 x 64 pixels.

| Property | Value |
|---|---:|
| Texture width | 64 pixels |
| Texture height | 64 pixels |
| Actual wall height | 1 map unit |
| Projected wall height | 86.6 screen pixels |

We need to determine two things.

## 8.1. Horizontal Texture Position (X)

When the ray hits the wall, we already know its intersection coordinates.

We can use the intersection coordinate along the wall to determine which horizontal part of the texture should be displayed.

For our example, the wall is on the horizontal grid boundary at Y = 4.

Assuming the wall segment runs from X = 4 to X = 5, our ray intersects it at X = 4.423.

Therefore:

Wall hit position = Intersection X - Wall segment start X

Wall hit position = 4.423 - 4

Wall hit position = 0.423

This means the ray hits approximately 42.3% along the wall segment.

We multiply this fraction by the texture width:

Texture X = Wall hit position x Texture width

Texture X = 0.423 x 64

**Texture X = approximately 27**

Therefore, we use approximately column 27 of the texture image for this vertical strip.

## 8.2. Vertical Texture Position (Y)

We already calculated the top and bottom screen positions of the wall.

Now we can determine which vertical part of the texture corresponds to each pixel between those two positions.

The top of the projected wall corresponds to the top of the texture, while the bottom of the projected wall corresponds to the bottom of the texture.

Formula:

Texture Y = ((Screen Y - Wall top) / Projected wall height) x Texture height

For example, at the middle of the projected wall:

Texture Y = ((50 - 6.7) / 86.6) x 64

Texture Y = (43.3 / 86.6) x 64

Texture Y = 0.5 x 64

**Texture Y = 32**

This means the middle screen pixel of the wall corresponds approximately to row 32 of the texture.

We repeat this calculation for every pixel in the vertical strip.

## 8.3. Drawing the Texture

Finally, we have both texture coordinates:

- Texture X: Which column of the texture to use.
- Texture Y: Which row of the texture to use.

We retrieve the colour from the texture image using these coordinates and use `putpixel()` to draw that colour onto the corresponding screen pixel.

We repeat this for every pixel in the strip, and then move on to the next strip.

By repeating this process across all 20 strips, we gradually construct the textured wall on the window.

This is known as texture mapping.

