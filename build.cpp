// Your portfolio. Edit the text below, then press Ctrl+Shift+B in VS Code.
// That rebuilds index.html, which is the file the website shows.
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using std::string;

struct Card  { string label, title, text; };
// A photo: file name, width, height (in pixels) and a short description
struct Photo { string file; int width, height; string alt; };
struct Project { string label, title, text; std::vector<Photo> photos; };
struct Skill { string group; std::vector<string> items; };

// ================= EDIT YOUR DETAILS HERE =================
const string NAME     = "Manishka Asrani";
const string EMAIL    = "manishkaasrani@gmail.com";
const string LINKEDIN = "https://linkedin.com/in/manishka-asrani";
const string INTRO    = "I'm Manishka Asrani, a Robotics & AI undergraduate at TIET with hands-on experience in "
                        "autonomous navigation, UAV simulation, robotic mechanism design and mechanical prototyping.";

const std::vector<string> HERO_TAGS = {"ROS 2", "UAVs", "SolidWorks", "Sensor Integration"};

const std::vector<Skill> SKILLS = {
    {"Programming",             {"Python", "C", "C++"}},
    {"Robotics & Simulation",   {"ROS 2", "Gazebo", "RViz", "MATLAB", "Simulink"}},
    {"AI & Machine Learning",   {"TensorFlow", "Scikit-learn", "Pandas"}},
    {"Mechanical Design & CAD", {"SolidWorks", "AutoCAD", "CAD Modeling"}},
    {"Manufacturing",           {"3D Printing", "Cura", "Rapid Prototyping"}},
    {"Databases & Other",       {"MySQL", "Sensor Integration", "Mechanical Assembly"}},
};

const std::vector<Card> EXPERIENCE = {
    {"JUN - JUL 2026 · TIET", "Summer Intern, UAV Indoor Navigation",
     "Built a Gazebo UAV simulation with ROS 2 communication and RViz visualisation, and integrated camera, 2D LiDAR, IMU and ultrasonic sensors. Faculty mentor: Dr. Sachin Kansal."},
    {"OCT 2024 - AUG 2026 · MARS, TIET", "Core Team Member, Mechanical Department",
     "Designed a 5-DOF robotic arm and gripper for the International Rover Challenge 2026, supported fabrication and assembly, and led recruitment and onboarding."},
    {"OCT 2024 - SEP 2025 · ENACTUS TIET", "Team Member",
     "Researched social impact business models, represented Enactus Thapar at Envision'25 and Enactus Nationals'25, and contributed to projects Aarohan and Atrangi."},
};

// Photos live in assets/projects/
const std::vector<Project> PROJECTS = {
    {"IRC 2026 · MAHE, UDUPI", "🏆 International Rover Challenge: Champions",
     "1st Place at the International Rover Challenge 2026, Space Robotics Society.",
     {{"irc-trophy.jpg", 960, 1280, "Holding the IRC 2026 champions trophy"},
      {"irc-rover.jpg", 1280, 720, "Our rover with its robotic arm on the competition field"}}},
    {"ROVER MANIPULATION", "5-DOF Robotic Arm with Parallel Gripper",
     "Designed and developed for rover manipulation, contributing to a 1st Place finish at IRC 2026.",
     {{"arm5-rover.jpg", 1206, 1185, "5-DOF arm mounted on the rover at night"},
      {"arm5-gripper.jpg", 736, 1250, "Parallel gripper lifting a box"}}},
    {"AUTONOMOUS SYSTEMS", "UAV Based Indoor Navigation",
     "ROS 2 and Gazebo simulation integrating camera, 2D LiDAR, IMU and ultrasonic sensors for perception and navigation.",
     {{"uav-rviz.jpg", 1206, 1004, "RViz view tracking three UAVs"},
      {"uav-gazebo.jpg", 717, 628, "Gazebo simulation of three UAVs outside an indoor arena"}}},
    {"PICK AND PLACE", "4-DOF Robotic Manipulator",
     "Designed for pick-and-place work, with inverse kinematics study and torque calculations.",
     {{"arm4-arm.jpg", 960, 1280, "Assembled robotic manipulator with gripper"},
      {"arm4-build.jpg", 1206, 1200, "Assembling the manipulator in the lab"}}},
    {"SUCTION ROBOTICS", "Window Cleaning Robot",
     "Vacuum-suction robotic system for automated window cleaning, focused on design and adhesion.",
     {}},
    // Not on your resume. Remove the // to show them again.
    // {"MOBILE ROBOTICS", "PRISM / Pipeline Rover", "Pipeline inspection and mobile robotics.", {}},
    // {"SOFTWARE", "NA Browser", "Java and JavaFX browser application.", {}},
};

const std::vector<Card> EDUCATION = {
    {"SEP 2024 - PRESENT", "Thapar Institute of Engineering & Technology, Patiala", "B.E. Robotics & Artificial Intelligence"},
    {"MARCH 2024", "Delhi Public School, R.K. Puram, Delhi", "Higher Secondary, CBSE Class XII: 83.60%"},
};

const std::vector<Card> RESEARCH = {
    {"OCT 2026 - PRESENT · URF-II", "Negative-pressure Operator for Vertical Ascent",
     "Awarded the Undergraduate Research Fellowship (Round II) for a one-year project on vertical ascent mechanisms. Faculty mentor: Dr. Ashish Singla, TIET."},
};

const std::vector<Card> AWARDS = {
    {"CERTIFICATION", "Machine Learning", "CodeChef"},
    {"ACADEMIC EXCELLENCE", "Blue Tie Award", "6 years of academic excellence, DPS R.K. Puram."},
    {"ACADEMIC EXCELLENCE", "Blue Blazer Award", "3 years of academic excellence, DPS R.K. Puram."},
};
// ================= END OF YOUR DETAILS =================

// Lets you type & < > normally in the text above
string esc(const string& s) {
    string out;
    for (char c : s) {
        if (c == '&') out += "&amp;";
        else if (c == '<') out += "&lt;";
        else if (c == '>') out += "&gt;";
        else out += c;
    }
    return out;
}

string tags(const std::vector<string>& items) {
    string h = "<div class=\"tags\">";
    for (const auto& t : items) h += "<span class=\"tag\">" + esc(t) + "</span>";
    return h + "</div>";
}

string card(const Card& c, const string& extra = "") {
    return "<article class=\"card" + extra + "\"><div class=\"card-label\">" + esc(c.label) +
           "</div><h3>" + esc(c.title) + "</h3><p>" + esc(c.text) + "</p></article>\n";
}

string cards(const std::vector<Card>& list) {
    string h;
    for (const auto& c : list) h += card(c);
    return h;
}

// Photos on the left at equal height (never cropped), description on the right
string project(const Project& p) {
    string h = "<article class=\"project\">\n";
    if (!p.photos.empty()) {
        double total = 0;
        for (const auto& ph : p.photos) total += double(ph.width) / ph.height;
        h += "<div class=\"photos\" style=\"width:" + std::to_string(int(total * 300)) + "px\">\n";
        for (const auto& ph : p.photos)
            h += "<img src=\"assets/projects/" + ph.file + "\" width=\"" + std::to_string(ph.width) +
                 "\" height=\"" + std::to_string(ph.height) + "\" alt=\"" + esc(ph.alt) +
                 "\" style=\"flex:" + std::to_string(double(ph.width) / ph.height) + " 1 0%\">\n";
        h += "</div>\n";
    }
    return h + "<div class=\"caption\"><div class=\"card-label\">" + esc(p.label) + "</div><h3>" +
           esc(p.title) + "</h3><p>" + esc(p.text) + "</p></div>\n</article>\n";
}

string section(const string& id, const string& label, const string& heading, const string& body) {
    return "<section class=\"content-section\" id=\"" + id + "\"><div class=\"eyebrow\">" + label +
           "</div><h2>" + heading + "</h2>\n" + body + "</section>\n";
}

int main() {
    std::ofstream page("index.html");
    if (!page) { std::cerr << "Could not write index.html\n"; return 1; }

    page << R"HTML(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="description" content="Robotics and AI engineering portfolio">
<link rel="icon" href="assets/favicon.svg" type="image/svg+xml">
<link rel="stylesheet" href="style.css">
)HTML";
    page << "<title>" << esc(NAME) << " | Robotics &amp; AI</title>\n</head>\n<body>\n"
         << "<a class=\"skip\" href=\"#skills\">Skip to content</a>\n<main class=\"site\">\n"
         << "<header><a class=\"brand\" href=\"#home\">" << esc(NAME) << "</a>\n";
    page << R"HTML(<nav aria-label="Main navigation">
<a href="#skills">Skills</a><a href="#projects">Projects</a><a href="#experience">Experience</a>
<a href="#research">Research</a><a href="#education">Education</a><a class="contact-nav" href="#contact">Contact</a>
</nav></header>

<section class="hero" id="home">
  <div class="hero-copy">
    <div class="eyebrow">ROBOTICS · AI · ENGINEERING</div>
    <h1>Building the<br>future, <span class="pink">one</span><br>robot at a time<span class="green">.</span></h1>
)HTML";
    page << "<p class=\"intro\">" << esc(INTRO) << "</p>\n"
         << "<a class=\"cta solid\" href=\"#projects\">Explore my work ↓</a><a class=\"cta\" href=\"#contact\">Get in touch</a>\n"
         << tags(HERO_TAGS) << "\n</div>\n";
    page << R"HTML(    <div class="robot-area" aria-label="Interactive 5-DOF robotic manipulator">
      <canvas class="robot-canvas" id="robotCanvas" role="img" aria-label="5-DOF robotic manipulator that follows the cursor"></canvas>
      <div class="joints" id="joints"></div>
      <div class="robot-note"><span id="robotHint">MOVE: AIM · HOLD CLICK: GRIP · SCROLL ON ARM: WRIST ROLL</span> · <span class="green">● TRACKING</span></div>
    </div>
</section>
)HTML";

    string skills = "<div class=\"cards\">\n";
    for (const auto& s : SKILLS)
        skills += "<article class=\"card\"><h3>" + esc(s.group) + "</h3>" + tags(s.items) + "</article>\n";
    page << section("skills", "01 / SKILLS", "My engineering toolkit.", skills + "</div>\n");
    string work;
    for (const auto& p : PROJECTS) work += project(p);
    page << section("projects", "02 / ACHIEVEMENTS &amp; PROJECTS", "Selected engineering work.", work);
    page << section("experience", "03 / EXPERIENCE", "Engineering experience.",
                    "<div class=\"cards stack\">" + cards(EXPERIENCE) + "</div>");
    page << section("research", "04 / RESEARCH", "Current research.",
                    "<div class=\"cards stack\">" + cards(RESEARCH) + "</div>");
    page << section("education", "05 / EDUCATION", "Academic background.",
                    "<div class=\"cards\">" + cards(EDUCATION) + "</div>");
    page << section("awards", "06 / CERTIFICATES &amp; AWARDS", "Recognition.",
                    "<div class=\"cards\">" + cards(AWARDS) + "</div>");

    string contact = "<p class=\"section-copy\">Interested in robotics, research or internship opportunities? Let's connect.</p>\n"
                     "<a class=\"cta solid\" href=\"mailto:" + EMAIL + "\">Email me ↗</a>"
                     "<a class=\"cta\" href=\"" + LINKEDIN + "\">LinkedIn ↗</a>\n";
    page << section("contact", "07 / CONTACT", "Let's build something.", contact);

    page << "<footer><span>© 2027 " << esc(NAME) << "</span>"
         << "<span>Designed around curiosity &amp; engineering <span class=\"pink\">♥</span></span></footer>\n"
         << "</main>\n<script src=\"script.js\"></script>\n</body>\n</html>\n";
    std::cout << "index.html updated\n";
}
