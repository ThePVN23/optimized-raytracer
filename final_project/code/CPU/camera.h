#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"

#include <algorithm>
#include <cstdint>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define CALLBACK __stdcall


static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}        

class camera {
  public:
    double aspect_ratio      = 1.0;
    int    image_width       = 100;
    int    samples_per_pixel = 10;
    int    max_depth         = 10;

    double vfov     = 90;
    point3 lookfrom = point3(0,0,0);
    point3 lookat   = point3(0,0,-1);
    vec3   vup      = vec3(0,1,0);

    double defocus_angle = 0;
    double focus_dist = 10;

    // renders the full image to standard output
    void render(const hittable& world) {
        initialize();

        std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

        for (int j = 0; j < image_height; j++) {
            std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
            for (int i = 0; i < image_width; i++) {
                color pixel_color(0,0,0);
                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(i, j);
                    pixel_color += ray_color(r, max_depth, world);
                }
                write_color(std::cout, pixel_samples_scale * pixel_color);
            }
        }
        std::clog << "\rDone.                 \n";
    }

    // selects either gui or console progressive rendering
    void render_progressive(const hittable& world, bool use_gui = true) {
        initialize();

#ifdef _WIN32
        if (use_gui)
            render_progressive_gui(world);
        else
            render_progressive_console(world);
#else
        render_progressive_console(world);
#endif
    }

  private:
    int    image_height;
    double pixel_samples_scale;
    point3 center;
    point3 pixel00_loc;
    vec3   pixel_delta_u;
    vec3   pixel_delta_v;
    vec3   u, v, w;
    vec3   defocus_disk_u;
    vec3   defocus_disk_v;

    // initializes camera geometry and viewport setup
    void initialize() {
        image_height = int(image_width / aspect_ratio);
        image_height = (image_height < 1) ? 1 : image_height;

        pixel_samples_scale = 1.0 / samples_per_pixel;

        center = lookfrom;

        auto theta = degrees_to_radians(vfov);
        auto h = std::tan(theta/2);
        auto viewport_height = 2 * h * focus_dist;
        auto viewport_width = viewport_height * (double(image_width)/image_height);

        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        vec3 viewport_u = viewport_width * u;
        vec3 viewport_v = viewport_height * -v;

        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        auto viewport_upper_left = center - (focus_dist * w) - viewport_u/2 - viewport_v/2;
        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
        defocus_disk_u = u * defocus_radius;
        defocus_disk_v = v * defocus_radius;
    }

    // generates a ray through a sampled pixel location
    ray get_ray(int i, int j) const {
        auto offset = sample_square();
        auto pixel_sample = pixel00_loc
                          + ((i + offset.x()) * pixel_delta_u)
                          + ((j + offset.y()) * pixel_delta_v);

        auto ray_origin = (defocus_angle <= 0) ? center : defocus_disk_sample();
        auto ray_direction = pixel_sample - ray_origin;

        return ray(ray_origin, ray_direction);
    }

    // returns a random offset inside a unit square
    vec3 sample_square() const {
        return vec3(random_double() - 0.5, random_double() - 0.5, 0);
    }

    // returns a random point inside a disk
    vec3 sample_disk(double radius) const {
        return radius * random_in_unit_disk();
    }

    // samples a point on the defocus disk for depth of field
    point3 defocus_disk_sample() const {
        auto p = random_in_unit_disk();
        return center + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
    }

    // recursively traces rays and computes pixel color
    color ray_color(const ray& r, int depth, const hittable& world) const {
        if (depth <= 0)
            return color(0,0,0);

        hit_record rec;
        if (world.hit(r, interval(0.001, infinity), rec)) {
            ray scattered;
            color attenuation;
            if (rec.mat->scatter(r, rec, attenuation, scattered))
                return attenuation * ray_color(scattered, depth-1, world);
            return color(0,0,0);
        }

        vec3 unit_direction = unit_vector(r.direction());
        auto a = 0.5*(unit_direction.y() + 1.0);
        return (1.0-a)*color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);
    }

    // progressively renders the image in the console
    void render_progressive_console(const hittable& world) {
        std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

        for (int i = 0; i < image_width; ++i) {
            std::clog << "\rColumn " << i+1 << "/" << image_width << std::flush;
            for (int j = 0; j < image_height; ++j) {
                color pixel_color(0,0,0);
                for (int sample = 0; sample < samples_per_pixel; ++sample) {
                    ray r = get_ray(i, j);
                    pixel_color += ray_color(r, max_depth, world);
                }
                write_color(std::cout, pixel_samples_scale * pixel_color);
            }
        }
        std::clog << "\rDone.                 \n";
    }

#ifdef _WIN32

    // progressively renders the image in a windows gui window
    void render_progressive_gui(const hittable& world) {
        std::vector<uint32_t> framebuffer(image_width * image_height);

        WNDCLASSW wc = {};
        wc.lpfnWndProc = WindowProc;

        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = L"RayTracingWindow";

        if (!RegisterClassW(&wc)) {
            std::cerr << "Failed to register window class\n";
            return;
        }

        int win_w = image_width;
        int win_h = image_height;

        const int max_win_w = 1280;
        const int max_win_h = 720;

        if (win_w > max_win_w) win_w = max_win_w;
        if (win_h > max_win_h) win_h = max_win_h;

        HWND hwnd = CreateWindowExW(
            0,
            L"RayTracingWindow",
            L"Ray Tracing - Progressive Column",
            WS_OVERLAPPEDWINDOW | WS_VISIBLE,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            win_w,
            win_h,
            nullptr,
            nullptr,
            wc.hInstance,
            nullptr
        );

        if (!hwnd) {
            std::cerr << "Failed to create window\n";
            return;
        }

        HDC hdc = GetDC(hwnd);

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = image_width;
        bmi.bmiHeader.biHeight = -image_height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;

        HBITMAP hBitmap = CreateDIBSection(
            hdc,
            &bmi,
            DIB_RGB_COLORS,
            &bits,
            nullptr,
            0
        );

        if (!hBitmap) {
            std::cerr << "Failed to create DIB section\n";
            ReleaseDC(hwnd, hdc);
            DestroyWindow(hwnd);
            return;
        }

        HDC memDC = CreateCompatibleDC(hdc);
        SelectObject(memDC, hBitmap);

        for (int i = 0; i < image_width; ++i) {
            for (int j = 0; j < image_height; ++j) {
                color pixel_color(0,0,0);

                for (int sample = 0; sample < samples_per_pixel; ++sample) {
                    ray r = get_ray(i, j);
                    pixel_color += ray_color(r, max_depth, world);
                }

                color final = pixel_samples_scale * pixel_color;

                final = color(
                    linear_to_gamma(final.x()),
                    linear_to_gamma(final.y()),
                    linear_to_gamma(final.z())
                );

                static const interval intensity(0.0, 0.999);

                uint8_t r = uint8_t(256 * intensity.clamp(final.x()));
                uint8_t g = uint8_t(256 * intensity.clamp(final.y()));
                uint8_t b = uint8_t(256 * intensity.clamp(final.z()));

                size_t idx = j * image_width + i;

                framebuffer[idx] =
                    (uint32_t(b) << 16) |
                    (uint32_t(g) << 8)  |
                    uint32_t(r);
            }

            memcpy(bits, framebuffer.data(), framebuffer.size() * sizeof(uint32_t));

            SetStretchBltMode(hdc, HALFTONE);

            StretchBlt(
                hdc,
                0,
                0,
                win_w,
                win_h,
                memDC,
                0,
                0,
                image_width,
                image_height,
                SRCCOPY
            );

            MSG msg;

            while (PeekMessage(&msg, hwnd, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessage(&msg);

                if (msg.message == WM_QUIT) {
                    DeleteDC(memDC);
                    DeleteObject(hBitmap);
                    ReleaseDC(hwnd, hdc);
                    DestroyWindow(hwnd);
                    return;
                }
            }

            std::clog << "\rColumn " << i+1 << "/" << image_width << std::flush;
        }

        std::clog << "\rRendering finished. Close the window to exit.\n";

        MSG msg;

        while (GetMessage(&msg, hwnd, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        DeleteDC(memDC);
        DeleteObject(hBitmap);
        ReleaseDC(hwnd, hdc);
    }

#endif
};

#endif