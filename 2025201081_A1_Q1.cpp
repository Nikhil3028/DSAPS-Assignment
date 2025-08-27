#include <iostream>
#include <opencv2/opencv.hpp>
#include <cmath>
#include <cstring>
#include <cstdlib>
using namespace std;
using namespace cv;

// allocation of 3d matrix
int*** allocate_mat(int ht, int wd, int d) {
    int*** mat = new int**[ht];
    for (int i = 0; i < ht; i++) {
        mat[i] = new int*[wd];
        for (int j = 0; j < wd; j++) {
            mat[i][j] = new int[d];
            for (int k = 0; k < d; k++) mat[i][j][k] = 0;
        }
    }
    return mat;
}

// free 3d matrix
void free_mat(int*** mat, int ht, int wd) {
    for (int i = 0; i < ht; i++) {
        for (int j = 0; j < wd; j++) delete[] mat[i][j];
        delete[] mat[i];
    }
    delete[] mat;
}

// calculate energy
int*** calc_eng(int*** img_mat, int img_h, int img_w) {
    int*** ene = allocate_mat(img_h, img_w, 1);
    for (int i = 0; i < img_h; i++) {
        for (int j = 0; j < img_w; j++) {
            if (i == 0 || i == img_h-1 || j == 0 || j == img_w-1) {
                ene[i][j][0] = 1000000;
            } else {
                int g_y_r = abs(img_mat[i+1][j][0] - img_mat[i-1][j][0]);
                int g_y_g = abs(img_mat[i+1][j][1] - img_mat[i-1][j][1]);
                int g_y_b = abs(img_mat[i+1][j][2] - img_mat[i-1][j][2]);

                int g_x_r = abs(img_mat[i][j+1][0] - img_mat[i][j-1][0]);
                int g_x_g = abs(img_mat[i][j+1][1] - img_mat[i][j-1][1]);
                int g_x_b = abs(img_mat[i][j+1][2] - img_mat[i][j-1][2]);

                ene[i][j][0] = (int) sqrt(
                    g_x_r*g_x_r + g_x_g*g_x_g + g_x_b*g_x_b +
                    g_y_r*g_y_r + g_y_g*g_y_g + g_y_b*g_y_b
                );
            }
        }
    }
    return ene;
}

// DP for vertical seam
void compute_dp_vertical(int*** ene, int*** dp, int img_h, int img_w) {
    for (int j = 0; j < img_w; j++) dp[0][j][0] = ene[0][j][0];
    for (int i = 1; i < img_h; i++) {
        for (int j = 0; j < img_w; j++) {
            int min_val = dp[i-1][j][0];
            if (j > 0) min_val = min(min_val, dp[i-1][j-1][0]);
            if (j < img_w-1) min_val = min(min_val, dp[i-1][j+1][0]);
            dp[i][j][0] = ene[i][j][0] + min_val;
        }
    }
}

// DP for horizontal seam
void compute_dp_horizontal(int*** ene, int*** dp, int img_h, int img_w) {
    for (int i = 0; i < img_h; i++) dp[i][0][0] = ene[i][0][0];
    for (int j = 1; j < img_w; j++) {
        for (int i = 0; i < img_h; i++) {
            int min_val = dp[i][j-1][0];
            if (i > 0) min_val = min(min_val, dp[i-1][j-1][0]);
            if (i < img_h-1) min_val = min(min_val, dp[i+1][j-1][0]);
            dp[i][j][0] = ene[i][j][0] + min_val;
        }
    }
}

// backtrack vertical seam
int* find_vertical_seam(int*** dp, int img_h, int img_w) {
    int* seam = new int[img_h];
    int min_idx = 0;
    for (int j = 1; j < img_w; j++)
        if (dp[img_h-1][j][0] < dp[img_h-1][min_idx][0]) min_idx = j;
    seam[img_h-1] = min_idx;
    for (int i = img_h-2; i >= 0; i--) {
        int prev = seam[i+1];
        int best = prev;
        if (prev > 0 && dp[i][prev-1][0] < dp[i][best][0]) best = prev-1;
        if (prev < img_w-1 && dp[i][prev+1][0] < dp[i][best][0]) best = prev+1;
        seam[i] = best;
    }
    return seam;
}

// backtrack horizontal seam
int* find_horizontal_seam(int*** dp, int img_h, int img_w) {
    int* seam = new int[img_w];
    int min_idx = 0;
    for (int i = 1; i < img_h; i++)
        if (dp[i][img_w-1][0] < dp[min_idx][img_w-1][0]) min_idx = i;
    seam[img_w-1] = min_idx;
    for (int j = img_w-2; j >= 0; j--) {
        int prev = seam[j+1];
        int best = prev;
        if (prev > 0 && dp[prev-1][j][0] < dp[best][j][0]) best = prev-1;
        if (prev < img_h-1 && dp[prev+1][j][0] < dp[best][j][0]) best = prev+1;
        seam[j] = best;
    }
    return seam;
}

// highlight seam
void highlight_vertical_seam(int*** img_mat, int* seam, int img_h) {
    for (int i = 0; i < img_h; i++) {
        int col = seam[i];
        img_mat[i][col][0] = 0;
        img_mat[i][col][1] = 255;
        img_mat[i][col][2] = 0;
    }
}
void highlight_horizontal_seam(int*** img_mat, int* seam, int img_w) {
    for (int j = 0; j < img_w; j++) {
        int row = seam[j];
        img_mat[row][j][0] = 0;
        img_mat[row][j][1] = 255;
        img_mat[row][j][2] = 0;
    }
}

// remove seams
void remove_vertical_seam(int*** img_mat, int* seam, int img_h, int& img_w) {
    for (int i = 0; i < img_h; i++) {
        int col = seam[i];
        for (int j = col; j < img_w - 1; j++) {
            img_mat[i][j][0] = img_mat[i][j+1][0];
            img_mat[i][j][1] = img_mat[i][j+1][1];
            img_mat[i][j][2] = img_mat[i][j+1][2];
        }
    }
    img_w--;
}
void remove_horizontal_seam(int*** img_mat, int* seam, int& img_h, int img_w) {
    for (int j = 0; j < img_w; j++) {
        int row = seam[j];
        for (int i = row; i < img_h - 1; i++) {
            img_mat[i][j][0] = img_mat[i+1][j][0];
            img_mat[i][j][1] = img_mat[i+1][j][1];
            img_mat[i][j][2] = img_mat[i+1][j][2];
        }
    }
    img_h--;
}

// convert to cv::Mat
Mat toMat(int*** img_mat, int img_h, int img_w) {
    Mat out(img_h, img_w, CV_8UC3);
    for (int i = 0; i < img_h; i++) {
        for (int j = 0; j < img_w; j++) {
            out.at<Vec3b>(i, j)[0] = img_mat[i][j][2];
            out.at<Vec3b>(i, j)[1] = img_mat[i][j][1];
            out.at<Vec3b>(i, j)[2] = img_mat[i][j][0];
        }
    }
    return out;
}

// resizing functions

void hor_res(int***& img_mat, int& img_h, int& img_w, int target_w, int target_h) {

     // horizontal resizing

    while (img_h > target_h) {
        int*** ene = calc_eng(img_mat, img_h, img_w);
        int*** dp  = allocate_mat(img_h, img_w, 1);

        compute_dp_horizontal(ene, dp, img_h, img_w);
        int* seam = find_horizontal_seam(dp, img_h, img_w);

        highlight_horizontal_seam(img_mat, seam, img_w);
        Mat step = toMat(img_mat, img_h, img_w);
        imshow("Seam Carving", step);
        waitKey(3);

        remove_horizontal_seam(img_mat, seam, img_h, img_w);

        delete[] seam;
        free_mat(dp, img_h, img_w);
        free_mat(ene, img_h, img_w);
    }
}

void ver_res(int***& img_mat, int& img_h, int& img_w, int target_w, int target_h) {

    // vertical resizing
    while (img_w > target_w) {
        int*** ene = calc_eng(img_mat, img_h, img_w);
        int*** dp  = allocate_mat(img_h, img_w, 1);

        compute_dp_vertical(ene, dp, img_h, img_w);
        int* seam = find_vertical_seam(dp, img_h, img_w);

        highlight_vertical_seam(img_mat, seam, img_h);
        Mat step = toMat(img_mat, img_h, img_w);
        imshow("Seam Carving", step);
        waitKey(3);

        remove_vertical_seam(img_mat, seam, img_h, img_w);

        delete[] seam;
        free_mat(dp, img_h, img_w);
        free_mat(ene, img_h, img_w);
    }

   
}

// main
int main(int arg_count, char* argv[]) {
    if (arg_count != 4) {
        cout << "error:wrong input ";
        return 1;
    }

    string name_of_file = argv[1];
    Mat image = imread(name_of_file, IMREAD_COLOR);
    if (image.empty()) {
        cout << "Error: not able to open or find the image" << endl;
        return 1;
    }

    int img_h = image.rows;
    int img_w = image.cols;
    int target_w = atoi(argv[2]);
    int target_h = atoi(argv[3]);


    // allocation of matrix for image
    int*** img_mat = new int**[img_h];
    for (int i = 0; i < img_h; i++) {
        img_mat[i] = new int*[img_w];
        for (int j = 0; j < img_w; j++) {
            img_mat[i][j] = new int[3];
            Vec3b pixel = image.at<Vec3b>(i, j);
            img_mat[i][j][0] = pixel[2];
            img_mat[i][j][1] = pixel[1];
            img_mat[i][j][2] = pixel[0];
        }
    }
    // callign the function for horizontal and vertical resizing
    hor_res(img_mat, img_h, img_w, target_w, target_h);
    ver_res(img_mat, img_h, img_w, target_w, target_h);

    Mat final_out = toMat(img_mat, img_h, img_w);

    // Extract file name from path
    size_t pos = name_of_file.find_last_of("/\\");
    string file_n = (pos == string::npos) ? name_of_file : name_of_file.substr(pos + 1);
    
    // saving the output image
    string out_name = "out_" + file_n;
    imwrite(out_name, final_out);

     
    // display the final output
    imshow("Final Seam Carved Image", final_out);
    waitKey(0);   
    destroyAllWindows();

    return 0;
}
