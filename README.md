# C++ Exercise

## Objective:

Write a C++ command-line application that loads an image, detects simple geometric shapes (specifically triangles and rectangles/squares), draws bounding boxes around them, and reports the count of each shape found.

We are providing an initial implementation, and you need to modify it to meet the requirements. A couple of sample images are provided. Make sure they produce the expected output.

## Requirements:

1.  **Input:** The program should accept a single command-line argument: the path to an input image file (e.g., `./shape_detector image.png`).
2.  **Output:**
    * Save the original image in an OpenCV window with bounding boxes drawn around the detected shapes.
        * Use a distinct color for triangle bounding boxes (e.g., green).
        * Use a different distinct color for rectangle bounding boxes (e.g., blue).
    * Print the final counts to the console, like:
        ```
        Detected Shapes:
        - Triangles: 3
        - Rectangles: 5
        ```
3.  **Code Quality:**
    * Write clean, readable, and well-commented C++ code.
    * Use standard C++ features and OpenCV functions appropriately.
    * Include basic error handling (e.g., invalid arguments, file not found).

## Evaluation Criteria:

* **Correctness:** Does the program load the image, detect shapes accurately, and display/report counts correctly?
* **OpenCV Usage:** Is the candidate familiar with the necessary OpenCV functions and concepts (image loading, preprocessing, contours, drawing)?
* **C++ Skills:** Is the code well-structured, readable, and robust? Is error handling implemented?
* **Problem Solving:** Did the candidate choose a reasonable preprocessing and detection strategy?

## Submission

- Create a zip file exercise.zip
- After it's unzipped, it should contain the project source code.
- Share the zip on Upwork and list the limitations if any.
- The program MUST run inside Docker. We will run your script using the following command:

```shell
unzip exercise.zip
cd exercise
docker build -t exercise .
docker run -v $PWD:/data exercise /data/sample1.jpeg
```