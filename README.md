_This project has been created as part of the 42 curriculum by syee and selow for cub3D_

# Parsing

These flowcharts show how the configuration file, map, textures, and colors are parsed.

# 1.0 Main Logic
![Main parsing flow](readme_assets/main_flow.png)

# 2.0 Map Parsing
![Map parsing flow](readme_assets/map_parsing_flow.png)

# 3.0 Texture Parsing
![Texture parsing flow](readme_assets/texture_parsing_flow.png)

# Rendering

# 1.0 How Do We Draw a Wall onto the Window?

- To draw anything onto the window, we use `putpixel()` to colour individual pixels.
![Drawing individual pixels in the window](readme_assets/putpixel.png)

- What do we draw in this program ? **WALLS**
	- However, before we can draw the wall, we need to determine its height on the screen.
	- Imagine the player is standing directly in front of a wall, looking straight at it. The player's eye level is aligned with the middle of the wall.
	- From this perspective, we can imagine two right-angled triangles:
		- One triangle extends from the player's eye level to the top of the wall.
		- The other triangle extends from the player's eye level to the bottom of the wall.
	- Using trigonometry, we can determine how tall the wall appears on the screen.![Vertical wall projection](readme_assets/vertical_rendering.png)

# 2.0 How Do We Render the Wall Across the Window?
During the rendering process, we work from the left side of the window towards the right.

![Horizontal rendering](readme_assets/horizontal_rendering.png)

- Instead of drawing the entire wall at once, we calculate and draw it one vertical strip at a time.
- Each strip represents a small portion of the window.

# 3.0 Understanding the Field of View (FOV)

Now that we understand how to draw walls, we need to determine what part of the game world the player can actually see. This is where the Field of View (FOV) comes in.

- The FOV determines how wide the player's viewing area is.

- For this example, we establish a horizontal FOV of 60 degrees. 
	```
	The viewing angle is divided into two equal parts:

	Half FOV = 60 / 2
	Half FOV = 30 degrees

	Therefore:
	- Left boundary = -30 degrees.
	- Right boundary = +30 degrees.
	```
- If we make the FOV narrower, we see a smaller portion of the world, making objects appear larger.
- If we make the FOV wider, we see a larger portion of the world, making objects appear smaller.

![Field of view](readme_assets/FOV.png)

Therefore, establishing the FOV is important because it determines the viewing boundaries of the camera and which parts of the world should be rendered.

# 4.0 How Do We Determine What Is Inside the Field of View?

Now that we have established the horizontal FOV, how do we actually determine what the player sees within that viewing area?

- This figure shows how the plane is divided into angles, and how the player percieves them : 
	![Viewing angles for each player direction](readme_assets/map_angles.png)

- During the rendering process, we divide the window into several vertical strips and process them from left to right.

![Window divided into vertical strips](readme_assets/window_strips.png)

- Each strip corresponds to an imaginary line, known as a ray, which is cast from the player's position towards a particular direction within the established FOV or boundry.

![FOV boundaries and map coordinates](<readme_assets/FOV boundry.png>)

- The ray travels through the map until it encounters a wall. When it does, we record the intersection coordinates and calculate the distance between the player and the wall.

We repeat this process for every strip until we have determined what wall each strip should display.

## 4.1 What Is A Ray And How Does It Work?

Now that we understand how rays are cast from the player's position, the next step is to determine how they travel through the map and detect walls.

- A ray is an imaginary line that travels from the player's position in a specific direction within the established FOV. Its purpose is to determine whether there is a wall in that direction and, if so, how far away it is.
	- To determine whether a ray encounters a wall, we need to track its position as it travels through the map.
	- One straightforward approach is to move along the ray in small increments, checking whether each new position falls inside a wall.
	- We repeat this process until the ray eventually enters a wall.

Once the ray hits a wall, we can record the intersection point and calculate the distance between the player's position and the wall.
![Ray stepping through map grid cells](readme_assets/incremental_stepping.png)
This gives us the information needed to determine which wall should be displayed for the corresponding vertical strip of the screen



## 4.2 How Do We Make Raycasting More Efficient Using DDA?
As we saw in the previous section, one way to detect a wall is to move along the ray in small increments and check whether each position falls inside a wall.

However, this approach has a few drawbacks:

    Unnecessary checks: We may check many positions within the same grid cell, even though nothing changes until the ray enters another cell.

    Small increments: If the increments are too large, the ray might skip over a wall. If they are too small, we end up performing more checks than necessary.

    Repeated calculations: We continuously check positions along the ray, even when we only need to know which grid cell the ray enters next.

This is where DDA (Digital Differential Analyzer) comes in.

Instead of moving along the ray in small increments, DDA takes advantage of how our map is divided into a grid.

Rather than checking arbitrary positions along the ray, DDA calculates the distance to the next vertical and horizontal grid boundaries.

    Vertical boundary: The boundary between the current column and the next column.

    Horizontal boundary: The boundary between the current row and the next row.

DDA then determines which boundary the ray will reach first and advances to that intersection.

Once the ray enters the next grid cell, we check whether that cell contains a wall.

    If it does, we have found the wall intersection.

    If it does not, we repeat the process and move towards the next grid boundary.

Example: Tracing a Ray Using DDA

Let's walk through an example where the player starts at position (5, 5) and casts a ray towards the northwest.

At each step, DDA calculates the distance to the next horizontal and vertical grid boundaries to determine which one the ray will encounter first.

In this example, the ray reaches the horizontal grid boundary at Y = 4 first, at the intersection point (4.423, 4).

Insert your DDA grid intersection illustration here.

The ray then enters the neighbouring grid cell, where we check whether it contains a wall.

If the cell is empty, DDA continues to the next closest grid boundary. This process repeats until the ray encounters a wall.

By doing this, we only check the grid cells that the ray actually passes through, rather than checking multiple positions within the same cell.



# 5.0 How Do We Calculate the Vertical Projection of the Wall?

So far, we have focused on finding the wall's intersection coordinates and calculating its distance from the player.

However, we still need to determine how tall the wall should appear vertically on the screen.

To do this, we establish a Vertical Field of View (VFOV), just like we did with the horizontal FOV.

For this example, let's assume our vertical FOV is also 60 degrees.

Since the player's eye level is positioned at the centre of the screen, the vertical viewing angle is divided into two equal parts:

Half VFOV = 60 / 2

Half VFOV = 30 degrees

- Upper viewing boundary = +30 degrees.
- Lower viewing boundary = -30 degrees.

## 5.1 Calculating the Vertical Viewing Range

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

## 5.2 Calculating the Projected Wall Height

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



## 5.3 Determining the Top and Bottom Screen Positions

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


# 6.0 How Do We Prevent the Fisheye Effect?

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

# 7.0 How Do We Apply Textures onto the Wall?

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

## 7.1 Horizontal Texture Position (X)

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

## 7.2 Vertical Texture Position (Y)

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

## 7.3 Drawing the Texture

Finally, we have both texture coordinates:

- Texture X: Which column of the texture to use.
- Texture Y: Which row of the texture to use.

We retrieve the colour from the texture image using these coordinates and use `putpixel()` to draw that colour onto the corresponding screen pixel.

We repeat this for every pixel in the strip, and then move on to the next strip.

By repeating this process across all 20 strips, we gradually construct the textured wall on the window.

This is known as texture mapping.

