#include "helpers.h"
#include "math.h"

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float avg =
                (float) (image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3;
            avg = round(avg);
            image[i][j].rgbtBlue = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtRed = avg;
        }
    }

    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {

            int t1 = image[i][j].rgbtRed;
            int t2 = image[i][j].rgbtGreen;
            int t3 = image[i][j].rgbtBlue;

            image[i][j].rgbtRed = round(fmin(.393 * t1 + .769 * t2 + .189 * t3, 255));
            image[i][j].rgbtGreen = round(fmin(.349 * t1 + .686 * t2 + .168 * t3, 255));
            image[i][j].rgbtBlue = round(fmin(.272 * t1 + .534 * t2 + .131 * t3, 255));
        }
    }

    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // int tred = image[i][width - j].rgbtRed;
            // int tgreen = image[i][width - j].rgbtGreen;
            // int tblue = image[i][width - j].rgbtblue;

            // image[i][width - j].rgbtRed = image[i][j].rgbtRed;
            // image[i][width - j].rgbtGreen = image[i][j].rgbtGreen;
            // image[i][width - j].rgbtBlue = image[i][j].rgbtBlue;

            // image[i][j].rgbtRed = tred;
            // image[i][j].rgbtGreen = tgreen;
            // image[i][j].rgbtBlue = tblue;

            RGBTRIPLE t = image[i][width - j - 1];
            image[i][width - j - 1] = image[i][j];
            image[i][j] = t;
        }
    }

    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 1; i < height - 1; i++)
    {
        for (int j = 1; j < width - 1; j++)
        {

            int sumr = 0;
            int sumg = 0;
            int sumb = 0;

            // computing avg of all pixels around
            for (int c = i - 1; c < i + 2; c++)
            {
                for (int d = j - 1; d < j + 2; d++)
                {
                    sumr += copy[c][d].rgbtRed;
                    sumg += copy[c][d].rgbtGreen;
                    sumb += copy[c][d].rgbtBlue;
                }
            }
            image[i][j].rgbtRed = round(sumr / 9.0);
            image[i][j].rgbtGreen = round(sumg / 9.0);
            image[i][j].rgbtBlue = round(sumb / 9.0);
        }
    }

    // all pixels except edge ones are blurred

    // for row 0
    for (int j = 1; j < width - 1; j++)
    {
        int sumr = 0;
        int sumg = 0;
        int sumb = 0;
        for (int c = 0; c < 2; c++)
        {
            for (int d = j - 1; d < j + 2; d++)
            {
                sumr += copy[c][d].rgbtRed;
                sumg += copy[c][d].rgbtGreen;
                sumb += copy[c][d].rgbtBlue;
            }
        }
        image[0][j].rgbtRed = round(sumr / 6.0);
        image[0][j].rgbtGreen = round(sumg / 6.0);
        image[0][j].rgbtBlue = round(sumb / 6.0);
    }

    // for last row
    for (int j = 1; j < width - 1; j++)
    {
        int sumr = 0;
        int sumg = 0;
        int sumb = 0;

        for (int c = height - 2; c < height; c++)
        {
            for (int d = j - 1; d < j + 2; d++)
            {
                sumr += copy[c][d].rgbtRed;
                sumg += copy[c][d].rgbtGreen;
                sumb += copy[c][d].rgbtBlue;
            }
        }
        image[height - 1][j].rgbtRed = round(sumr / 6.0);
        image[height - 1][j].rgbtGreen = round(sumg / 6.0);
        image[height - 1][j].rgbtBlue = round(sumb / 6.0);
    }

    // for first column
    for (int i = 1; i < height - 1; i++)
    {
        int sumr = 0;
        int sumg = 0;
        int sumb = 0;

        for (int c = i - 1; c < i + 2; c++)
        {
            for (int d = 0; d < 2; d++)
            {
                sumr += copy[c][d].rgbtRed;
                sumg += copy[c][d].rgbtGreen;
                sumb += copy[c][d].rgbtBlue;
            }
        }
        image[i][0].rgbtRed = round(sumr / 6.0);
        image[i][0].rgbtGreen = round(sumg / 6.0);
        image[i][0].rgbtBlue = round(sumb / 6.0);
    }

    // for last column
    for (int i = 1; i < height - 1; i++)
    {
        int sumr = 0;
        int sumg = 0;
        int sumb = 0;
        for (int c = i - 1; c < i + 2; c++)
        {
            for (int d = width - 2; d < width; d++)
            {
                sumr += copy[c][d].rgbtRed;
                sumg += copy[c][d].rgbtGreen;
                sumb += copy[c][d].rgbtBlue;
            }
        }
        image[i][width - 1].rgbtRed = round(sumr / 6.0);
        image[i][width - 1].rgbtGreen = round(sumg / 6.0);
        image[i][width - 1].rgbtBlue = round(sumb / 6.0);
    }

    // only the corner 4 pixels left
    int sumr = 0;
    int sumg = 0;
    int sumb = 0;
    for (int c = 0; c < 2; c++)
    {
        for (int d = 0; d < 2; d++)
        {
            sumr += copy[c][d].rgbtRed;
            sumg += copy[c][d].rgbtGreen;
            sumb += copy[c][d].rgbtBlue;
        }
    }
    image[0][0].rgbtRed = round(sumr / 4.0);
    image[0][0].rgbtGreen = round(sumg / 4.0);
    image[0][0].rgbtBlue = round(sumb / 4.0);

    sumr = 0;
    sumg = 0;
    sumb = 0;
    for (int c = 0; c < 2; c++)
    {
        for (int d = width - 2; d < width; d++)
        {
            sumr += copy[c][d].rgbtRed;
            sumg += copy[c][d].rgbtGreen;
            sumb += copy[c][d].rgbtBlue;
        }
    }
    image[0][width - 1].rgbtRed = round(sumr / 4.0);
    image[0][width - 1].rgbtGreen = round(sumg / 4.0);
    image[0][width - 1].rgbtBlue = round(sumb / 4.0);

    sumr = 0;
    sumg = 0;
    sumb = 0;
    for (int c = height - 2; c < height; c++)
    {
        for (int d = 0; d < 2; d++)
        {
            sumr += copy[c][d].rgbtRed;
            sumg += copy[c][d].rgbtGreen;
            sumb += copy[c][d].rgbtBlue;
        }
    }
    image[height - 1][0].rgbtRed = round(sumr / 4.0);
    image[height - 1][0].rgbtGreen = round(sumg / 4.0);
    image[height - 1][0].rgbtBlue = round(sumb / 4.0);

    sumr = 0;
    sumg = 0;
    sumb = 0;
    for (int c = height - 2; c < height; c++)
    {
        for (int d = width - 2; d < width; d++)
        {
            sumr += copy[c][d].rgbtRed;
            sumg += copy[c][d].rgbtGreen;
            sumb += copy[c][d].rgbtBlue;
        }
    }
    image[height - 1][width - 1].rgbtRed = round(sumr / 4.0);
    image[height - 1][width - 1].rgbtGreen = round(sumg / 4.0);
    image[height - 1][width - 1].rgbtBlue = round(sumb / 4.0);

    return;
}
