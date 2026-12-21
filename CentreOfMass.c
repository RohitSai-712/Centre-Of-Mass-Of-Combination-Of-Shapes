#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() 
{
    int n, i, shape, type;
    double area, x_c, y_c;
    double sum_A = 0.0, sum_Ax = 0.0, sum_Ay = 0.0;

    printf("Enter the total number of 2D components (plates + holes): ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) 
    {
        printf("\n--- Component %d ---\n", i);
        printf("Select Shape (1: Rectangle, 2: Circle, 3: Right Triangle): ");
        scanf("%d", &shape);

        printf("Is it a Solid Plate or a Hole? (1: Solid, -1: Hole): ");
        scanf("%d", &type);

        if (shape == 1) 
        {
            double width, height, x0, y0;
            printf("Enter width and height: ");
            scanf("%lf %lf", &width, &height);
            printf("Enter bottom-left corner coordinates (x0 y0): ");
            scanf("%lf %lf", &x0, &y0);

            area = width * height;
            x_c = x0 + width / 2.0;
            y_c = y0 + height / 2.0;

        } 
        else if (shape == 2) 
        {
            double radius, x0, y0;
            printf("Enter radius: ");
            scanf("%lf", &radius);
            printf("Enter center coordinates (x0 y0): ");
            scanf("%lf %lf", &x0, &y0);

            area = PI * radius * radius;
            x_c = x0;
            y_c = y0;

        } 
        else if (shape == 3) 
        {
            double base, height, x0, y0;
            int orient;
            printf("Enter positive base and height: ");
            scanf("%lf %lf", &base, &height);
            printf("Enter 90-degree corner coordinates (x0 y0): ");
            scanf("%lf %lf", &x0, &y0);

            printf("Select Orientation from 90-deg corner:\n");
            printf("  1: Right & Up    (|_ )\n");
            printf("  2: Left & Up     ( _|)\n");
            printf("  3: Left & Down   ( ‾|)\n");
            printf("  4: Right & Down  (|‾ )\n");
            printf("Choice: ");
            scanf("%d", &orient);

            area = 0.5 * base * height;

            if (orient == 1) 
            {
                x_c = x0 + base / 3.0;
                y_c = y0 + height / 3.0;
            } 
            else if (orient == 2) 
            {
                x_c = x0 - base / 3.0;
                y_c = y0 + height / 3.0;
            } 
            else if (orient == 3) 
            {
                x_c = x0 - base / 3.0;
                y_c = y0 - height / 3.0;
            } 
            else if (orient == 4) 
            {
                x_c = x0 + base / 3.0;
                y_c = y0 - height / 3.0;
            }
            else 
            {
                printf("Invalid orientation! Skipping component.\n");
                continue;
            }
        } 
        else 
        {
            printf("Invalid shape selected! Skipping component.\n");
            continue;
        }

        // Apply negative sign if the component is a hole
        area = area * type;

        sum_A += area;
        sum_Ax += area * x_c;
        sum_Ay += area * y_c;
    }

    if (fabs(sum_A) < 1e-9) 
    {
        printf("\nError: Net area is zero or invalid.\n");
    } else 
    {
        double x_cm = sum_Ax / sum_A;
        double y_cm = sum_Ay / sum_A;
        printf("\n==============================\n");
        printf("Net Area: %.4lf\n", sum_A);
        printf("Center of Mass (Xcm, Ycm): (%.4lf, %.4lf)\n", x_cm, y_cm);
        printf("==============================\n");
    }

    return 0;
}