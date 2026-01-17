#include <iostream>
#include "Histogram.hpp"
#include "CSVExport.hpp"
#include "IntegerInput.hpp"
#include "PathFinders.hpp"
#include "BinaryTree.hpp"




#include <cstdlib>

static int run_cmd(const std::string& cmd) {
    int rc = std::system(cmd.c_str());
    return rc;
}



int main() {
    Histogram<double, int> histogram = Histogram<double, int>([](const double& n) {return (double)n;});

    bool running = true;
    while (running) {
        try {

            std::cout << "Menu:\n"
                      << "1.Add values\n"
                      << "2.Set bins count\n"
                      << "3.Clear histogram\n"
                      << "4.Get result in console\n"
                      << "4.Visualize\n"
                      << "0.Exit\n"
                    ;
    
            int opt = get_integer_input("Your choice: ");
            switch (opt) 
            {
                case 1:{
                    int count = get_integer_input("Enter values count: "); 
                    Array_Sequence<double> values = Array_Sequence<double>(count);
                    if (count != 0) std::cout << "Enter values:" << std::endl;
    
                    for (int i = 0; i < count; i++) {
                        int value = get_integer_input("");
                        values.set(i, double(value)); 
                    }
    
                    histogram.add_values(values);
                    break;
                }
    
                case 2:{
                    int count = get_integer_input("Enter bins count: ");
                    histogram.set_min_bins_count(count);
                    break;
                }
    
                case 3:{
                    histogram.clear();
                    break;
                }
    
                case 4:{
                    auto map = histogram.get_result();
    
                    for (int i = 0; i < map.get_size(); i++) {
                        auto& pair = map.get(i);
                        auto& cur_range = pair.first;
    
                        std::cout << "[" << cur_range.left << ", " << cur_range.right << "): ";
                        std::cout << pair.second << std::endl;
                    }
                    break;
                }
    
                case 5: {
                    auto result = histogram.get_result();
    
                    const std::string exe_dir = dirname_of(get_exe_path());
                    const std::string project_root = parent_n(exe_dir, 2);
    
                    const std::string python = join_path(project_root, ".venv/bin/python");
                    const std::string script = join_path(project_root, "scripts/plot_hist.py");
    
                    const std::string csv_file = "/tmp/histogram.csv";
                    const std::string svg_file = "/tmp/histogram.svg";
    
                    export_histogram_csv(result, csv_file);
    
                    const std::string cmd_plot = python + " " + script + " " + csv_file + " " + svg_file;
                    int rc1 = run_cmd(cmd_plot);
                    if (rc1 != 0) throw std::runtime_error("Plot failed: " + cmd_plot);
    
                    const std::string cmd_open = "xdg-open " + svg_file;
                    int rc2 = run_cmd(cmd_open);
                    if (rc2 != 0) throw std::runtime_error("xdg-open failed");
    
                    std::cout << "Saved: " << csv_file << "\nOpened: " << svg_file << "\n";
                    break;
                }
    
                case 0:
                    running = false;
                    break;
    
                default:
                    std::cout << "No such option\n";
                    break;
            }
    
        } catch(std::runtime_error& e) {
            std::cout << e.what() << std::endl;
        }
        
        std::cout << std::endl;
        
    }

    

    return 0;
}