/**
 * joinGame.js
 * Handles join game functionality
 */

import { CSS_CLASSES, MESSAGES, PROTOCOL, CLOSE_CODE } from './constants.js';
import { setStatus, transitionToActiveConnection, handleWebSocketClose, displayMessage } from './utils.js';

/**
 * Initializes join game functionality
 * @param {Object} elements - DOM elements
 * @param {Object} state - Application state
 * @param {Function} resetCallback - Callback to reset state
 */
export function initJoinGame(elements, state, resetCallback) {
    const {
        gameIdInput,
        joinGameBtn,
        joinGameStatus,
        createGamePanel,
        joinGamePanel,
        connectionControls,
        messagesContainer,
        messageInput
    } = elements;

    // Join Game button handler
    joinGameBtn.addEventListener('click', () => {
        const gameId = gameIdInput.value.trim();

        if (!gameId) {
            setStatus(joinGameStatus, MESSAGES.ENTER_GAME_ID, CSS_CLASSES.ERROR);
            return;
        }

        setStatus(joinGameStatus, MESSAGES.CONNECTING);

        // Set join connection state
        state.isJoinConnection = true;
        state.expectedJoinResponse = `${PROTOCOL.JOIN_PREFIX} ${gameId}`;

        try {
            // Create WebSocket connection
            state.ws = new WebSocket(state.wsUrl);

            // Connection opened successfully
            state.ws.onopen = (event) => {
                console.log('WebSocket connection established for joining game');
                setStatus(joinGameStatus, MESSAGES.JOINING_GAME);

                // Send JOIN message
                const joinMessage = `${PROTOCOL.JOIN_PREFIX} ${gameId}`;
                state.ws.send(joinMessage);
                console.log(`Sent: ${joinMessage}`);
            };

            // Connection failed
            state.ws.onerror = (error) => {
                console.error('WebSocket error:', error);
                setStatus(joinGameStatus, MESSAGES.CONNECTION_FAILED, CSS_CLASSES.ERROR);
                state.isJoinConnection = false;
            };

            // Connection closed
            state.ws.onclose = (event) => {
                handleWebSocketClose(event, () => {
                    resetCallback();
                    state.ws = null;
                });
                state.isJoinConnection = false;
            };

            // Handle server responses
            state.ws.onmessage = (event) => {
                console.log('Server response:', event.data);

                if (state.isJoinConnection) {
                    // Expecting JOIN response
                    if (event.data === state.expectedJoinResponse) {
                        console.log('Received expected JOIN response');
                        setStatus(joinGameStatus, MESSAGES.JOINED_GAME, CSS_CLASSES.SUCCESS);

                        // Transition to active connection UI
                        transitionToActiveConnection(
                            { createGamePanel, joinGamePanel, connectionControls, messagesContainer, messageInput },
                            `Joined game: ${gameId}`,
                            state.ws,
                            (event) => handleWebSocketClose(event, () => {
                                resetCallback();
                                state.ws = null;
                            })
                        );

                        // No longer a join connection
                        state.isJoinConnection = false;
                    } else {
                        // Unexpected message - close connection
                        console.error('Unexpected server message:', event.data);
                        state.ws.close(CLOSE_CODE.NORMAL, MESSAGES.UNEXPECTED_MESSAGE);
                    }
                } else {
                    // Regular echo message after joining
                    displayMessage(messagesContainer, event.data);
                }
            };

        } catch (error) {
            console.error('Error creating WebSocket:', error);
            setStatus(joinGameStatus, MESSAGES.CONNECTION_FAILED, CSS_CLASSES.ERROR);
            state.isJoinConnection = false;
        }
    });
}
