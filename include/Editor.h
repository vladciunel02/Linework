    //
    // Created by vlad on 10/30/26.
    //

    #ifndef PROIECTPOO_EDITOR_H
    #define PROIECTPOO_EDITOR_H
    #include "Drawing.h"
    #include <string>
    #include <iostream>
    #include <memory>
    class Editor {
    private:
        static constexpr double pasteOffset = 10.0;
        Drawing drawing;
        std::string currentLayer; //diferit fata de selectedLayerName, currentLayer 
                                  // e layerul curent, selectedLayerName e layerul shape ului selectat
        Shape* selectedShape = nullptr;
        std::string selectedLayerName; //tinem numele si nu layer ul, pot aparea probleme de memorie
        std::vector<Drawing> undoStack;
        std::vector<Drawing> redoStack;
        std::vector<std::unique_ptr<Shape>> clipboard; // pentru copy/paste
        void requireSelection() const;
        void clearSelection();
    public:
        explicit Editor(const Drawing& drawing);
        void executeAction(const std::string& action, std::ostream& os);
        void print(std::ostream& os) const;
        void select(const Point& cursorPosition, double tolerance, std::ostream& os);
        void move(const Point& offset, std::ostream& os);
        void moveTo(const Point& newPosition, std::ostream& os);
        void front(std::ostream& os);
        void back(std::ostream& os);
        void duplicate(const std::string& layerName, const std::string& newLayerName, std::ostream& os);
        void rename(const std::string& oldName, const std::string& newName, std::ostream& os);
        void remove(const std::string& layerName, std::ostream& os);
        void add(const std::string& layerName, std::ostream& os);
        void deleteShape(std::ostream& os);
        void resizeShape(double newWidth, double newHeight, std::ostream& os);
        void run(std::istream& is, std::ostream& os);
        void saveFile(const std::string& filename, std::ostream& os);
        void loadFile(const std::string& filename, std::ostream& os);
        void fillShape(const std::string& color, std::ostream& os);
        void strokeShape(const std::string& color, std::ostream& os);
        void strokeWidthShape(double width, std::ostream& os);
        void setFillOpacityShape(double opacity, std::ostream& os);
        void setStrokeOpacityShape(double opacity, std::ostream& os);
        void setStrokePatternShape(const std::string& pattern, std::ostream& os);
        void setStyleShape(const std::string& fillColor, const std::string& strokeColor, double strokeWidth, std::ostream& os);
        void createAndSelectShape(const std::string& layerName, const std::string& type, const Style& style,
                                     const Point& position, double width, double height, std::ostream& os);
        void setLayerVisibility(const std::string& layerName, bool visible, std::ostream& os);
        void listLayers(std::ostream& os) const;
        void info(std::ostream& os) const;
        static void help(std::ostream& os);
        void stats(std::ostream& os) const;
        void undo(std::ostream& os);
        void redo(std::ostream& os);
        void alignShape(const std::string& alignment, std::ostream& os);
        void title(const std::string& newTitle, std::ostream& os);
        void clearLayer(const std::string& layerName, std::ostream& os);
        void resizeCanvas(double newWidth, double newHeight, std::ostream& os);
        void scaleShape(double factor, std::ostream& os);
        void history(std::ostream& os) const;
        void flipShape(std::ostream& os);
        void exportSvg(const std::string& filename, std::ostream& os) const;
        void copy(std::ostream& os);
        void paste(std::ostream& os);
        void useLayer(const std::string& layerName, std::ostream& os);
        void moveLayerUp(const std::string& layerName, std::ostream& os);
        void moveLayerDown(const std::string& layerName, std::ostream& os);
        void moveLayer(const std::string& layerName, int index, std::ostream& os);
    };
    #endif //PROIECTPOO_EDITOR_H
