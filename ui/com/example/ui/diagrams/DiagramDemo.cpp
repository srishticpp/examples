// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: nodes joined by edges -- a flowchart, a dependency graph, and
// an editor for either.
//
// One control draws all three. What makes the first a flowchart is its
// shapes and its elbowed edges; what makes the second a dependency graph is
// that it was given no positions at all and worked them out from the edges;
// what makes the third an editor is one call, after which a node is dragged
// by its middle, an edge is drawn from the handle on a selected node, and
// Delete removes whatever is selected.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::diagram;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::diagrams {

/** @brief Shows nodes joined by edges: a flowchart, a dependency graph and more. */
class DiagramDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Diagrams"_s);

      shell->setSubtitle("A flowchart, a dependency graph, and an editor"_s);

      SafePointer<Row>    top  = SafePointer<Row>::create(12.0_sd);
      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      top->setLayoutParameters(top->layoutParameters().withGrow(1.0_sd)
                               .withShrink(1.0_sd));
      top->addChild(panel("A flowchart: the shape says what the step is, and "
                          "the label says which answer took you there"_s,
                          flowchart()));
      top->addChild(panel("A dependency graph: no positions were given -- the "
                          "layers were worked out from the edges"_s,
                          dependencies()));
      body->addChild(SafePointer<Component>(top));
      body->addChild(panel("An editor: drag a node to move it, drag from the "
                           "handle on its right to join another, Delete to "
                           "remove what is selected"_s,
                           editor(shell)));
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("Select a node or a line in the editor below"_s);
      shell->setCentredBounds(1180.0_sd, 860.0_sd);
      shell->open();
   }

private:

   /** @brief Positions of its own, flowchart shapes, and elbowed edges. */
   static SafePointer<Component> flowchart() {
      SafePointer<DiagramView> view = SafePointer<DiagramView>::create();

      view->addNode(node("start"_s, "Request"_s, NodeShape::ROUNDED,
                         150.0_sd, 8.0_sd));
      view->addNode(node("parse"_s, "Parse"_s, NodeShape::RECTANGLE,
                         150.0_sd, 88.0_sd));
      view->addNode(node("valid"_s, "Valid?"_s, NodeShape::DIAMOND,
                         150.0_sd, 168.0_sd));
      view->addNode(node("serve"_s, "Serve"_s, NodeShape::RECTANGLE,
                         20.0_sd, 262.0_sd));
      view->addNode(node("refuse"_s, "400"_s, NodeShape::PARALLELOGRAM,
                         290.0_sd, 262.0_sd));
      view->addNode(node("done"_s, "Reply"_s, NodeShape::ROUNDED,
                         150.0_sd, 350.0_sd));
      view->node("valid"_s)->setSize(Size(132.0_sd, 62.0_sd));

      const String order[5][2] = {
         { "start"_s, "parse"_s }, { "parse"_s, "valid"_s  },
         { "valid"_s, "serve"_s }, { "valid"_s, "refuse"_s },
         { "serve"_s, "done"_s  }
      };

      for (sint i = 0_si; i < 5_si; ++i) {
         view->connect(order[i][0], order[i][1])->setStyle(EdgeStyle::ORTHOGONAL);
      }
      view->connect("refuse"_s, "done"_s)->setStyle(EdgeStyle::ORTHOGONAL);
      view->edgeAt(2_si)->setLabel("yes"_s);
      view->edgeAt(3_si)->setLabel("no"_s);
      return(SafePointer<Component>(view));
   }

   /** @brief No positions at all: the layers come from the dependencies. */
   static SafePointer<Component> dependencies() {
      SafePointer<DiagramView> view  = SafePointer<DiagramView>::create();
      const Array<String>      names = Array<String>::of("lang"_s, "io"_s, "net"_s, "json"_s,
                                                         "httpclient"_s, "mcpclient"_s);

      for (sint i = 0_si; i < 6_si; ++i) {
         SafePointer<DiagramNode> made = SafePointer<DiagramNode>::create(
            names[i], names[i]);

         made->setShape(NodeShape::ROUNDED);
         made->setSize(Size(92.0_sd, 38.0_sd));
         view->addNode(made);
      }
      const String depends[6][2] = {
         { "lang"_s, "io"_s        }, { "lang"_s,       "net"_s        },
         { "io"_s,   "json"_s      }, { "net"_s,        "httpclient"_s },
         { "json"_s, "mcpclient"_s }, { "httpclient"_s, "mcpclient"_s  }
      };

      for (sint i = 0_si; i < 6_si; ++i) {
         view->connect(depends[i][0], depends[i][1])->setStyle(EdgeStyle::CURVED);
      }
      view->setArrangement(DiagramArrangement::LEFT_RIGHT);
      view->setLayerSpacing(40.0_sd);
      view->setNodeSpacing(16.0_sd);
      return(SafePointer<Component>(view));
   }

   /** @brief The same control, told it may be edited. */
   static SafePointer<Component> editor(SafePointer<SrishtiWindow> shell) {
      SafePointer<DiagramView> view = SafePointer<DiagramView>::create();

      view->addNode(node("read"_s, "Read"_s, NodeShape::RECTANGLE,
                         40.0_sd, 24.0_sd));
      view->addNode(node("work"_s, "Transform"_s, NodeShape::HEXAGON,
                         260.0_sd, 24.0_sd));
      view->addNode(node("write"_s, "Write"_s, NodeShape::RECTANGLE,
                         480.0_sd, 24.0_sd));
      view->addNode(node("log"_s, "Log"_s, NodeShape::ELLIPSE,
                         260.0_sd, 124.0_sd));
      (void)view->connect("read"_s, "work"_s);
      (void)view->connect("work"_s, "write"_s);
      view->connect("work"_s, "log"_s)->setDashed(true);
      view->setEditable(true);
      view->setGridShown(true);

      // What the editor did, said in the status bar: the view raises an
      // action naming what happened and a selection when what is selected
      // changes, so an application never has to watch the pointer itself.
      (void)view->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([shell, view](SafePointer<Event> raised) mutable {
            ActionEvent *action = Class::tryCast<ActionEvent>(raised.getPointer());

            if (action != null) {
               shell->setStatusText(String::format(
                                       "{}  --  {} nodes, {} edges"_s,
                                       action->commandId(), view->nodeCount(), view->edgeCount()));
            }
         }));
      (void)view->addEventListener(EventType::SELECTION_CHANGED,
                                   Function<void(SafePointer<Event>)>([shell, view](SafePointer<Event>) mutable {
            if (!view->selectedNodeId().isEmpty()) {
               shell->setStatusText("Selected the node "_s + view->selectedNodeId());
            } else if (view->selectedEdge() >= 0_si) {
               shell->setStatusText(String::format(
                                       "Selected the line from {} to {}"_s,
                                       view->edgeAt(view->selectedEdge())->from(),
                                       view->edgeAt(view->selectedEdge())->to()));
            } else {
               shell->setStatusText("Nothing selected"_s);
            }
         }));
      return(SafePointer<Component>(view));
   }

private:
   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /**
    * @brief One diagram in a box with a line about it.
    *
    * @details Inside a scroll view, because a diagram asks for the room its
    * nodes need and a window is not obliged to have it -- which is exactly what
    * `contentBounds()` is measured for.
    */
   static SafePointer<Component> panel(const String& says, SafePointer<Component> content) {
      SafePointer<Column>     column = SafePointer<Column>::create(4.0_sd);
      SafePointer<Column>     box    = SafePointer<Column>::create(0.0_sd);
      SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(content);

      scroll->setHorizontalPolicy(ScrollBarPolicy::AS_NEEDED);
      scroll->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      scroll->setLayoutParameters(scroll->layoutParameters().withGrow(1.0_sd)
                                  .withShrink(1.0_sd));
      box->setLayoutParameters(box->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      box->addChild(SafePointer<Component>(scroll));
      column->addChild(SafePointer<Component>(note(says)));
      column->addChild(SafePointer<Component>(box));
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd)
                                  .withShrink(1.0_sd));
      return(SafePointer<Component>(column));
   }

   static SafePointer<DiagramNode> node(const String& id, const String& text, NodeShape shape,
                                        sdouble x, sdouble y) {
      SafePointer<DiagramNode> made = SafePointer<DiagramNode>::create(id, text);

      made->setShape(shape);
      made->setPosition(Point(x, y));
      return(made);
   }
};
} // namespace com::example::ui::diagrams

SRISHTI_UI_MAIN(com::example::ui::diagrams::DiagramDemo)
