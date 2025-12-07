//
//  ContentView.swift
//  DopomaineDetectApp
//
//  Created by Chinthaka Devinda on 3/12/25.
//

import SwiftUI


@_silgen_name("dd_is_dopamine_hidejailbreak_present")
func dd_is_dopamine_hidejailbreak_present() -> Bool

enum JailbreakRiskLevel {
    case none
    case suspicious
    case high
}

final class JailbreakRiskEngine {

    static let shared = JailbreakRiskEngine()
    private init() {}

    func currentRiskLevel() -> JailbreakRiskLevel {
        var score = 0

        // 1. Dopamine/RootHide hook detection (strong signal)
        if dd_is_dopamine_hidejailbreak_present() {
            score += 5
        }

        // 2. Add your existing checks here (filesystem, fork, sandbox, etc.)
        // score += ...

        switch score {
        case 0:
            return .none
        case 1...4:
            return .suspicious
        default:
            return .high
        }
    }
}






struct ContentView: View {
    var body: some View {
        VStack {
            Image(systemName: "globe")
                .imageScale(.large)
                .foregroundColor(.accentColor)
           Text("Hello, world!")
            
            
            let risk = JailbreakRiskEngine.shared.currentRiskLevel()
           // Text("Hello, world! Riskkkk \(risk)")
            if risk == .high {
                //Text("Hello, world! Riskkkk \(risk)")
               // showJailbreakBlockedAlert()   // Your popup + disable sensitive flows
            } else if risk == .suspicious {
                // Optional: degrade functionality, add extra auth, or log telemetry
            }
        }
        .padding()
    }
}

struct ContentView_Previews: PreviewProvider {
    static var previews: some View {
        ContentView()
    }
}
